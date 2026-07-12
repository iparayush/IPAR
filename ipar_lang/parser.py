"""Parser for IPAR: recursive descent parser supporting modern symbol syntax."""

from .errors import ParseError
from . import ast_nodes as ast

class Parser:
    def __init__(self, tokens):
        self.tokens = tokens
        self.pos = 0

    def current(self):
        return self.tokens[self.pos]

    def peek(self, offset=0):
        index = self.pos + offset
        if index >= len(self.tokens):
            return self.tokens[-1]
        return self.tokens[index]

    def check_type(self, type_):
        return self.current().type == type_

    def check_word(self, val):
        return self.current().type == "WORD" and self.current().value.lower() == val.lower()

    def advance(self):
        tok = self.current()
        if not self.check_type("EOF"):
            self.pos += 1
        return tok

    def expect_type(self, type_, expected_desc):
        if not self.check_type(type_):
            raise ParseError(
                f"I expected {expected_desc} here but found '{self.current().value}'.",
                self.current().line,
            )
        return self.advance()

    def expect_op(self, type_, value_desc):
        if not self.check_type(type_):
            raise ParseError(
                f"I expected the symbol '{value_desc}' here.",
                self.current().line,
            )
        return self.advance()

    def expect_word(self, val):
        if not self.check_word(val):
            raise ParseError(
                f"I expected the word '{val}' here but found '{self.current().value}'.",
                self.current().line,
            )
        return self.advance()

    def skip_newlines(self):
        while self.check_type("NEWLINE"):
            self.advance()

    def expect_newline_or_eof(self):
        if self.check_type("NEWLINE"):
            self.advance()
        elif not self.check_type("EOF"):
            raise ParseError(
                f"I expected the end of a line here but found '{self.current().value}'.",
                self.current().line,
            )

    # ---------- main entry point ----------

    def parse_program(self):
        statements = []
        self.skip_newlines()
        while not self.check_type("EOF"):
            stmt = self.parse_statement()
            if stmt is not None:
                statements.append(stmt)
            self.skip_newlines()
        return statements

    def parse_block_until(self, end_keywords):
        statements = []
        self.skip_newlines()
        while True:
            # Check if current word matches any end_keyword
            if self.check_type("WORD") and self.current().value.lower() in end_keywords:
                ender = self.current().value.lower()
                self.advance() # consume ender
                if ender != "elseif":
                    self.expect_newline_or_eof()
                return statements, ender
                
            if self.check_type("EOF"):
                expected = " or ".join(f'"{k}"' for k in end_keywords)
                raise ParseError(
                    f"The program ended but I was still waiting for {expected}.",
                    self.current().line,
                )
                
            stmt = self.parse_statement()
            if stmt is not None:
                statements.append(stmt)
            self.skip_newlines()

    # ---------- statements ----------

    def parse_statement(self):
        self.skip_newlines()
        tok = self.current()
        
        # Note comments are standalone statements
        if tok.type == "NOTE":
            self.advance()
            self.expect_newline_or_eof()
            return ast.NoteStatement(tok.value, tok.line)
            
        if tok.type != "WORD":
            # Might be an expression statement (e.g. Add(1, 2)) starting with something else (or list/map)
            expr = self.parse_expression()
            self.expect_newline_or_eof()
            return ast.ExpressionStatement(expr, tok.line)

        w = tok.value.lower()
        
        if w == "set":
            return self.parse_set()
        elif w == "increase":
            return self.parse_increase()
        elif w == "decrease":
            return self.parse_decrease()
        elif w == "ask":
            return self.parse_ask()
        elif w == "if":
            return self.parse_if()
        elif w == "while":
            return self.parse_while()
        elif w == "for":
            return self.parse_for()
        elif w == "function":
            return self.parse_function()
        elif w == "return":
            return self.parse_return()
        elif w == "add":
            # List addition: Add(val, list) or Add val to list
            # We can support: Add value to list
            return self.parse_add()
        elif w == "break":
            self.advance()
            self.expect_newline_or_eof()
            return ast.BreakStatement(tok.line)
        elif w in ("continue", "next"):
            self.advance()
            self.expect_newline_or_eof()
            return ast.ContinueStatement(tok.line)
        else:
            # Otherwise it's an expression statement (like a function call)
            expr = self.parse_expression()
            self.expect_newline_or_eof()
            return ast.ExpressionStatement(expr, tok.line)

    def parse_set(self):
        line = self.current().line
        self.advance() # set
        name_tok = self.expect_type("WORD", "variable name")
        self.expect_op("EQUAL", "=")
        val = self.parse_expression()
        self.expect_newline_or_eof()
        return ast.SetStatement(name_tok.value, val, line)

    def parse_increase(self):
        line = self.current().line
        self.advance() # increase
        name_tok = self.expect_type("WORD", "variable name")
        self.expect_word("by")
        val = self.parse_expression()
        self.expect_newline_or_eof()
        return ast.IncreaseStatement(name_tok.value, val, line)

    def parse_decrease(self):
        line = self.current().line
        self.advance() # decrease
        name_tok = self.expect_type("WORD", "variable name")
        self.expect_word("by")
        val = self.parse_expression()
        self.expect_newline_or_eof()
        return ast.DecreaseStatement(name_tok.value, val, line)

    def parse_show(self):
        line = self.current().line
        self.advance() # show or print
        self.expect_op("LPAREN", "(")
        val = self.parse_expression()
        self.expect_op("RPAREN", ")")
        self.expect_newline_or_eof()
        return ast.ShowStatement(val, line)

    def parse_ask(self):
        line = self.current().line
        self.advance() # ask
        name_tok = self.expect_type("WORD", "variable name")
        self.expect_newline_or_eof()
        return ast.AskStatement(name_tok.value, line)

    def parse_if(self):
        line = self.current().line
        self.advance() # if
        condition = self.parse_expression()
        self.expect_newline_or_eof()
        then_body, ender = self.parse_block_until(["elseif", "else", "end"])
        
        otherwise_if_clauses = []
        else_body = []
        
        while ender == "elseif":
            elif_line = self.current().line
            elif_cond = self.parse_expression()
            self.expect_newline_or_eof()
            elif_body, ender = self.parse_block_until(["elseif", "else", "end"])
            otherwise_if_clauses.append(
                ast.OtherwiseIfClause(elif_cond, elif_body, elif_line)
            )
            
        if ender == "else":
            else_body, _ = self.parse_block_until(["end"])
            
        return ast.IfStatement(
            condition, then_body, else_body, line,
            otherwise_if_clauses=otherwise_if_clauses,
        )

    def parse_while(self):
        line = self.current().line
        self.advance() # while
        condition = self.parse_expression()
        self.expect_newline_or_eof()
        body, _ = self.parse_block_until(["end"])
        return ast.WhileStatement(condition, body, line)

    def parse_for(self):
        line = self.current().line
        self.advance() # for
        item_tok = self.expect_type("WORD", "variable name")
        self.expect_word("in")
        list_expr = self.parse_expression()
        self.expect_newline_or_eof()
        body, _ = self.parse_block_until(["end"])
        return ast.ForEachStatement(item_tok.value, list_expr, body, line)

    def parse_function(self):
        line = self.current().line
        self.advance() # function
        name_tok = self.expect_type("WORD", "function name")
        self.expect_op("LPAREN", "(")
        params = []
        if not self.check_type("RPAREN"):
            params.append(self.expect_type("WORD", "parameter name").value)
            while self.check_type("COMMA"):
                self.advance()
                params.append(self.expect_type("WORD", "parameter name").value)
        self.expect_op("RPAREN", ")")
        self.expect_newline_or_eof()
        body, _ = self.parse_block_until(["end"])
        return ast.DefineStatement(name_tok.value, params, body, line)

    def parse_return(self):
        line = self.current().line
        self.advance() # return
        val = self.parse_expression()
        self.expect_newline_or_eof()
        return ast.GiveBackStatement(val, line)

    def parse_add(self):
        # Support Add val to list
        line = self.current().line
        self.advance() # add
        val = self.parse_expression()
        self.expect_word("to")
        name_tok = self.expect_type("WORD", "variable name")
        self.expect_newline_or_eof()
        return ast.AddToListStatement(name_tok.value, val, line)

    # ---------- expressions ----------

    def parse_expression(self):
        return self.parse_logical_or()

    def parse_logical_or(self):
        left = self.parse_logical_and()
        while self.check_type("WORD") and self.current().value.lower() == "or":
            self.advance()
            right = self.parse_logical_and()
            left = ast.BinaryOp("or", left, right, left.line)
        return left

    def parse_logical_and(self):
        left = self.parse_equality()
        while self.check_type("WORD") and self.current().value.lower() == "and":
            self.advance()
            right = self.parse_equality()
            left = ast.BinaryOp("and", left, right, left.line)
        return left

    def parse_equality(self):
        left = self.parse_comparison()
        while self.check_type("DOUBLE_EQUAL") or self.check_type("BANG_EQUAL"):
            op = self.advance()
            right = self.parse_comparison()
            op_name = "equal" if op.type == "DOUBLE_EQUAL" else "not_equal"
            left = ast.BinaryOp(op_name, left, right, left.line)
        return left

    def parse_comparison(self):
        left = self.parse_term()
        ops = {
            "GREATER": "greater",
            "LESS": "less",
            "GREATER_EQUAL": "at_least",
            "LESS_EQUAL": "at_most",
        }
        while self.current().type in ops:
            op_tok = self.advance()
            right = self.parse_term()
            left = ast.BinaryOp(ops[op_tok.type], left, right, left.line)
        return left

    def parse_term(self):
        left = self.parse_factor()
        while self.check_type("PLUS") or self.check_type("MINUS"):
            op = self.advance()
            right = self.parse_factor()
            op_name = "add" if op.type == "PLUS" else "subtract"
            left = ast.BinaryOp(op_name, left, right, left.line)
        return left

    def parse_factor(self):
        left = self.parse_unary()
        while self.check_type("STAR") or self.check_type("SLASH") or self.check_type("PERCENT"):
            op = self.advance()
            right = self.parse_unary()
            op_name = {
                "STAR": "multiply",
                "SLASH": "divide",
                "PERCENT": "modulo",
            }[op.type]
            left = ast.BinaryOp(op_name, left, right, left.line)
        return left

    def parse_unary(self):
        if self.check_type("WORD") and self.current().value.lower() == "not":
            line = self.current().line
            self.advance()
            operand = self.parse_unary()
            return ast.UnaryOp("not", operand, line)
        if self.check_type("MINUS"):
            line = self.current().line
            self.advance()
            operand = self.parse_unary()
            return ast.UnaryOp("negative", operand, line)
        return self.parse_primary()

    def parse_primary(self):
        tok = self.current()
        
        if tok.type == "NUMBER":
            self.advance()
            # Convert to float or int
            if "." in tok.value:
                val = float(tok.value)
            else:
                val = int(tok.value)
            return ast.NumberLiteral(val, tok.line)
            
        if tok.type == "STRING":
            self.advance()
            return ast.TextLiteral(tok.value, tok.line)
            
        if tok.type == "WORD":
            val_lower = tok.value.lower()
            if val_lower == "true":
                self.advance()
                return ast.BooleanLiteral(True, tok.line)
            if val_lower == "false":
                self.advance()
                return ast.BooleanLiteral(False, tok.line)
            if val_lower in ("null", "none"):
                self.advance()
                return ast.BooleanLiteral(None, tok.line)
                
            # Variable reference or Function call
            self.advance()
            # Check if followed by LPAREN (Function Call)
            if self.check_type("LPAREN"):
                self.advance() # consume (
                args = []
                if not self.check_type("RPAREN"):
                    args.append(self.parse_expression())
                    while self.check_type("COMMA"):
                        self.advance()
                        args.append(self.parse_expression())
                self.expect_op("RPAREN", ")")
                return ast.CallExpr(tok.value, args, tok.line)
                
            return ast.VariableRef(tok.value, tok.line)
            
        if tok.type == "LPAREN":
            self.advance()
            expr = self.parse_expression()
            self.expect_op("RPAREN", ")")
            return expr

        # List Literal [1, 2, 3]
        if tok.type == "LBRACKET":
            self.advance()
            items = []
            if not self.check_type("RBRACKET"):
                items.append(self.parse_expression())
                while self.check_type("COMMA"):
                    self.advance()
                    items.append(self.parse_expression())
            self.expect_op("RBRACKET", "]")
            return ast.ListLiteral(items, tok.line)

        # Map Literal {"name": "Ayush"}
        if tok.type == "LBRACE":
            self.advance()
            keys = []
            values = []
            if not self.check_type("RBRACE"):
                # First key-value pair
                key = self.parse_expression()
                self.expect_op("COLON", ":")
                val = self.parse_expression()
                keys.append(key)
                values.append(val)
                while self.check_type("COMMA"):
                    self.advance()
                    key = self.parse_expression()
                    self.expect_op("COLON", ":")
                    val = self.parse_expression()
                    keys.append(key)
                    values.append(val)
            self.expect_op("RBRACE", "}")
            return ast.MapLiteral(keys, values, tok.line)

        raise ParseError(
            f"Unexpected token '{tok.value}' in expression.",
            tok.line,
        )
