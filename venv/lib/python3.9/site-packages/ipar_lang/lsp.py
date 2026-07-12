import json
import sys
from .lexer import tokenize
from .parser import Parser
from .errors import IparError

class LspServer:
    def __init__(self):
        self.running = True

    def start(self):
        # Set stdout to binary mode to prevent newline translation
        sys.stdout = sys.stdout.detach() if hasattr(sys.stdout, 'detach') else sys.stdout
        
        while self.running:
            try:
                headers = {}
                while True:
                    line = self._read_line()
                    if not line:
                        break
                    line = line.decode('utf-8').strip()
                    if not line:
                        break
                    if ':' in line:
                        name, val = line.split(':', 1)
                        headers[name.strip().lower()] = val.strip()
                
                if not headers:
                    # EOF or connection closed
                    break
                
                content_length = int(headers.get('content-length', 0))
                if content_length == 0:
                    continue
                
                body = self._read_bytes(content_length)
                request = json.loads(body.decode('utf-8'))
                
                self.handle_message(request)
            except Exception as e:
                # Log to stderr in LSP format
                sys.stderr.write(f"LSP Error: {str(e)}\n")
                sys.stderr.flush()

    def _read_line(self):
        # Reads until \n or \r\n
        buf = bytearray()
        while True:
            char = sys.stdin.buffer.read(1)
            if not char:
                return buf
            buf.extend(char)
            if char == b'\n':
                return buf

    def _read_bytes(self, num_bytes):
        buf = bytearray()
        while len(buf) < num_bytes:
            chunk = sys.stdin.buffer.read(num_bytes - len(buf))
            if not chunk:
                break
            buf.extend(chunk)
        return buf

    def send_response(self, response):
        body = json.dumps(response).encode('utf-8')
        sys.stdout.write(f"Content-Length: {len(body)}\r\n\r\n".encode('utf-8'))
        sys.stdout.write(body)
        sys.stdout.flush()

    def handle_message(self, request):
        method = request.get('method')
        msg_id = request.get('id')
        
        if method == 'initialize':
            self.send_response({
                'jsonrpc': '2.0',
                'id': msg_id,
                'result': {
                    'capabilities': {
                        'textDocumentSync': 1, # Full sync
                    }
                }
            })
        elif method == 'initialized':
            pass
        elif method in ('textDocument/didOpen', 'textDocument/didChange', 'textDocument/didSave'):
            params = request.get('params', {})
            text_document = params.get('textDocument', {})
            uri = text_document.get('uri')
            
            content = ""
            if 'text' in text_document:
                content = text_document['text']
            elif 'contentChanges' in params:
                changes = params['contentChanges']
                if changes:
                    content = changes[0].get('text', '')
            
            if uri and content:
                self.publish_diagnostics(uri, content)
        elif method == 'shutdown':
            self.send_response({
                'jsonrpc': '2.0',
                'id': msg_id,
                'result': None
            })
        elif method == 'exit':
            self.running = False

    def publish_diagnostics(self, uri, content):
        diagnostics = []
        try:
            tokens = tokenize(content)
            Parser(tokens).parse_program()
        except IparError as e:
            # Get line number from error
            line = getattr(e, 'line', 1) or 1
            # LSP lines are 0-indexed
            lsp_line = max(0, line - 1)
            diagnostics.append({
                'range': {
                    'start': {'line': lsp_line, 'character': 0},
                    'end': {'line': lsp_line, 'character': 200}
                },
                'severity': 1, # Error
                'source': 'ipar',
                'message': str(e)
            })
        except Exception as e:
            diagnostics.append({
                'range': {
                    'start': {'line': 0, 'character': 0},
                    'end': {'line': 0, 'character': 200}
                },
                'severity': 1,
                'source': 'ipar',
                'message': f"Unexpected compiler error: {str(e)}"
            })

        self.send_response({
            'jsonrpc': '2.0',
            'method': 'textDocument/publishDiagnostics',
            'params': {
                'uri': uri,
                'diagnostics': diagnostics
            }
        })


def start_lsp_server():
    server = LspServer()
    server.start()
