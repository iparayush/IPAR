from . import ast_nodes as ast

class Formatter:
    def __init__(self, indent_width=4):
        self.indent_width = indent_width

    def format(self, statements):
        lines = []
        for stmt in statements:
            lines.append(self.format_statement(stmt, 0))
        return "\n".join(lines) + "\n"

    def format_statement(self, stmt, indent_level):
        indent = " " * (self.indent_width * indent_level)
        
        if isinstance(stmt, ast.SetStatement):
            val_str = self.format_expression(stmt.value)
            return f"{indent}Set {stmt.name} = {val_str}"
            
        elif isinstance(stmt, ast.IncreaseStatement):
            val_str = self.format_expression(stmt.value)
            return f"{indent}Increase {stmt.name} by {val_str}"
            
        elif isinstance(stmt, ast.DecreaseStatement):
            val_str = self.format_expression(stmt.value)
            return f"{indent}Decrease {stmt.name} by {val_str}"
            
        elif isinstance(stmt, ast.ShowStatement):
            val_str = self.format_expression(stmt.value)
            return f"{indent}Show({val_str})"
            
        elif isinstance(stmt, ast.AskStatement):
            return f"{indent}Ask {stmt.name}"
            
        elif isinstance(stmt, ast.IfStatement):
            cond_str = self.format_expression(stmt.condition)
            res = [f"{indent}If {cond_str}"]
            
            # then body
            for s in stmt.then_body:
                res.append(self.format_statement(s, indent_level + 1))
                
            # elseif clauses
            for clause in stmt.otherwise_if_clauses:
                elif_cond = self.format_expression(clause.condition)
                res.append(f"{indent}ElseIf {elif_cond}")
                for s in clause.body:
                    res.append(self.format_statement(s, indent_level + 1))
                    
            # else body
            if stmt.else_body:
                res.append(f"{indent}Else")
                for s in stmt.else_body:
                    res.append(self.format_statement(s, indent_level + 1))
                    
            res.append(f"{indent}End")
            return "\n".join(res)
            
        elif isinstance(stmt, ast.WhileStatement):
            cond_str = self.format_expression(stmt.condition)
            res = [f"{indent}While {cond_str}"]
            for s in stmt.body:
                res.append(self.format_statement(s, indent_level + 1))
            res.append(f"{indent}End")
            return "\n".join(res)
            
        elif isinstance(stmt, ast.RepeatStatement):
            count_str = self.format_expression(stmt.count)
            res = [f"{indent}Repeat {count_str} times"]
            for s in stmt.body:
                res.append(self.format_statement(s, indent_level + 1))
            res.append(f"{indent}End")
            return "\n".join(res)
            
        elif isinstance(stmt, ast.ForEachStatement):
            list_str = self.format_expression(stmt.list_expr)
            res = [f"{indent}For {stmt.item_name} in {list_str}"]
            for s in stmt.body:
                res.append(self.format_statement(s, indent_level + 1))
            res.append(f"{indent}End")
            return "\n".join(res)
            
        elif isinstance(stmt, ast.DefineStatement):
            param_str = ", ".join(stmt.params)
            res = [f"{indent}Function {stmt.name}({param_str})"]
            for s in stmt.body:
                res.append(self.format_statement(s, indent_level + 1))
            res.append(f"{indent}End")
            return "\n".join(res)
            
        elif isinstance(stmt, ast.GiveBackStatement):
            val_str = self.format_expression(stmt.value)
            return f"{indent}Return {val_str}"
            
        elif isinstance(stmt, ast.AddToListStatement):
            val_str = self.format_expression(stmt.value)
            return f"{indent}Add {val_str} to {stmt.list_name}"
            
        elif isinstance(stmt, ast.NoteStatement):
            return f"{indent}Note {stmt.comment_text}"
            
        elif isinstance(stmt, ast.ExpressionStatement):
            val_str = self.format_expression(stmt.expr)
            return f"{indent}{val_str}"

        elif isinstance(stmt, ast.BreakStatement):
            return f"{indent}Break"

        elif isinstance(stmt, ast.ContinueStatement):
            return f"{indent}Continue"
            
        else:
            raise ValueError(f"Unknown statement node: {type(stmt)}")

    def format_expression(self, expr):
        if isinstance(expr, ast.NumberLiteral):
            val = expr.value
            if isinstance(val, float) and val == int(val):
                return str(int(val))
            return str(val)
            
        elif isinstance(expr, ast.TextLiteral):
            return f'"{expr.value}"'
            
        elif isinstance(expr, ast.BooleanLiteral):
            if expr.value is None:
                return "Null"
            return "True" if expr.value else "False"
            
        elif isinstance(expr, ast.ListLiteral):
            items_str = ", ".join(self.format_expression(item) for item in expr.items)
            return f"[{items_str}]"
            
        elif isinstance(expr, ast.MapLiteral):
            pairs = []
            for k, v in zip(expr.keys, expr.values):
                pairs.append(f"{self.format_expression(k)}: {self.format_expression(v)}")
            return "{" + ", ".join(pairs) + "}"
            
        elif isinstance(expr, ast.VariableRef):
            return expr.name
            
        elif isinstance(expr, ast.BinaryOp):
            op_spellings = {
                "add": "+",
                "subtract": "-",
                "multiply": "*",
                "divide": "/",
                "modulo": "%",
                "equal": "==",
                "not_equal": "!=",
                "greater": ">",
                "less": "<",
                "at_least": ">=",
                "at_most": "<=",
                "and": "and",
                "or": "or",
            }
            op_str = op_spellings.get(expr.op, expr.op)
            left_str = self.format_expression(expr.left)
            right_str = self.format_expression(expr.right)
            return f"{left_str} {op_str} {right_str}"
            
        elif isinstance(expr, ast.UnaryOp):
            if expr.op == "not":
                operand_str = self.format_expression(expr.operand)
                return f"not {operand_str}"
            if expr.op == "negative":
                operand_str = self.format_expression(expr.operand)
                return f"-{operand_str}"
            return f"{expr.op} {self.format_expression(expr.operand)}"
            
        elif isinstance(expr, ast.CallExpr):
            name = expr.name
            if name.lower() in ("show", "print", "input", "length", "type"):
                name = name.capitalize()
            args_str = ", ".join(self.format_expression(arg) for arg in expr.args)
            return f"{name}({args_str})"
            
        else:
            raise ValueError(f"Unknown expression node: {type(expr)}")


def format_code(source: str) -> str:
    from .lexer import tokenize
    from .parser import Parser
    tokens = tokenize(source)
    parser = Parser(tokens)
    program = parser.parse_program()
    return Formatter().format(program)
