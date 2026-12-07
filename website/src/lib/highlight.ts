export interface HighlightToken {
  type: "comment" | "string" | "kw" | "decl" | "type" | "bool" | "builtin" | "fn" | "num" | "op" | "plain";
  text: string;
}

const CONTROL_KW = new Set(["if", "else", "while", "for", "in", "return", "break", "continue"]);
const DECL_KW = new Set(["fn", "let", "const", "struct", "import"]);
const TYPES = new Set(["int", "float", "bool", "string", "char", "void"]);
const BOOLS = new Set(["true", "false"]);
const BUILTINS = new Set([
  "print", "println", "Show", "input", "len", "push", "substring",
  "to_string", "parse_int", "panic", "assert", "read_file", "write_file",
  "file_exists", "ipar_exit"
]);

const TOKEN_RE = /(\/\*[\s\S]*?\*\/|\/\/[^\n]*|"(?:\\[\s\S]|[^"\\])*"|'(?:\\[\s\S]|[^'\\])*'|\b[0-9]+\.[0-9]+\b|\b[0-9]+\b|\b[a-zA-Z_][a-zA-Z0-9_]*\b|->|\.\.|\+\+|--|\+=|-=|\*=|\/=|%=|==|!=|<=|>=|&&|\|\||[+\-*/%=<>!(){}\[\]:;,.])/g;

export function tokenizeIpar(source: string): HighlightToken[] {
  const tokens: HighlightToken[] = [];
  let lastIndex = 0;
  TOKEN_RE.lastIndex = 0;

  let m: RegExpExecArray | null;
  while ((m = TOKEN_RE.exec(source)) !== null) {
    if (m.index > lastIndex) {
      tokens.push({ type: "plain", text: source.slice(lastIndex, m.index) });
    }
    const text = m[0];
    if (text.startsWith("//") || text.startsWith("/*")) {
      tokens.push({ type: "comment", text });
    } else if (text.startsWith('"') || text.startsWith("'")) {
      tokens.push({ type: "string", text });
    } else if (/^[0-9]/.test(text)) {
      tokens.push({ type: "num", text });
    } else if (/^[a-zA-Z_]/.test(text)) {
      if (CONTROL_KW.has(text)) tokens.push({ type: "kw", text });
      else if (DECL_KW.has(text)) tokens.push({ type: "decl", text });
      else if (TYPES.has(text)) tokens.push({ type: "type", text });
      else if (BOOLS.has(text)) tokens.push({ type: "bool", text });
      else if (BUILTINS.has(text)) tokens.push({ type: "builtin", text });
      else if (/^\s*\(/.test(source.slice(TOKEN_RE.lastIndex))) tokens.push({ type: "fn", text });
      else tokens.push({ type: "plain", text });
    } else {
      tokens.push({ type: "op", text });
    }
    lastIndex = TOKEN_RE.lastIndex;
  }

  if (lastIndex < source.length) {
    tokens.push({ type: "plain", text: source.slice(lastIndex) });
  }
  return tokens;
}

export const TOKEN_CLASSES: Record<HighlightToken["type"], string> = {
  comment: "text-[#7A8BA3] italic",
  string: "text-[#7EE787]",
  kw: "text-[#FF9E64] font-medium",
  decl: "text-[#20BCEB] font-medium",
  type: "text-[#5EEAD4]",
  bool: "text-[#C4B5FD]",
  builtin: "text-[#FFD84D]",
  fn: "text-[#79C0FF]",
  num: "text-[#FFD84D]",
  op: "text-[#CBD5E1]",
  plain: "text-[#F8FAFC]"
};
