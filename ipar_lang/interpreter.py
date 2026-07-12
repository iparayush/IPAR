"""Interpreter for IPAR: walks the AST produced by parser.py."""

from .errors import IparRuntimeError
from . import ast_nodes as ast
from .environment import Environment

class ReturnSignal(Exception):
    """Internal control-flow signal used by 'Return'."""
    def __init__(self, value):
        self.value = value


class BreakSignal(Exception):
    pass


class ContinueSignal(Exception):
    pass


class Interpreter:
    def __init__(self, input_func=input, output_func=print):
        self.global_env = Environment()
        self.functions = {}
        self.input_func = input_func
        self.output_func = output_func

    def run(self, statements):
        for stmt in statements:
            self.exec_statement(stmt, self.global_env)

    def exec_statement(self, stmt, env):
        method = getattr(self, f"exec_{type(stmt).__name__}", None)
        if method is None:
            raise IparRuntimeError(
                f"Internal error: I don't know how to run a {type(stmt).__name__}."
            )
        method(stmt, env)

    def exec_SetStatement(self, stmt, env):
        val = self.eval_expr(stmt.value, env)
        env.set_var(stmt.name, val)

    def exec_IncreaseStatement(self, stmt, env):
        current = env.get_var(stmt.name, stmt.line)
        amount = self.eval_expr(stmt.value, env)
        self._require_numbers(current, amount, stmt.line, "increase")
        env.update_var(stmt.name, current + amount, stmt.line)

    def exec_DecreaseStatement(self, stmt, env):
        current = env.get_var(stmt.name, stmt.line)
        amount = self.eval_expr(stmt.value, env)
        self._require_numbers(current, amount, stmt.line, "decrease")
        env.update_var(stmt.name, current - amount, stmt.line)

    def exec_ShowStatement(self, stmt, env):
        value = self.eval_expr(stmt.value, env)
        self.output_func(self.stringify(value))

    def exec_AskStatement(self, stmt, env):
        raw = self.input_func()
        env.set_var(stmt.name, self._parse_input_value(raw))

    def exec_IfStatement(self, stmt, env):
        cond = self.eval_expr(stmt.condition, env)
        self._require_bool(cond, stmt.line, "an 'if' condition")
        if cond:
            for s in stmt.then_body:
                self.exec_statement(s, env)
            return
        for clause in stmt.otherwise_if_clauses:
            elif_cond = self.eval_expr(clause.condition, env)
            self._require_bool(elif_cond, clause.line, "an 'elseif' condition")
            if elif_cond:
                for s in clause.body:
                    self.exec_statement(s, env)
                return
        for s in stmt.else_body:
            self.exec_statement(s, env)

    def exec_WhileStatement(self, stmt, env):
        while True:
            cond = self.eval_expr(stmt.condition, env)
            self._require_bool(cond, stmt.line, "a 'while' condition")
            if not cond:
                break
            try:
                for s in stmt.body:
                    self.exec_statement(s, env)
            except BreakSignal:
                break
            except ContinueSignal:
                continue

    def exec_RepeatStatement(self, stmt, env):
        count = self.eval_expr(stmt.count, env)
        if not isinstance(count, (int, float)) or isinstance(count, bool):
            raise IparRuntimeError("A 'repeat' count must be a number.", stmt.line)
        for _ in range(int(count)):
            try:
                for s in stmt.body:
                    self.exec_statement(s, env)
            except BreakSignal:
                break
            except ContinueSignal:
                continue

    def exec_ForEachStatement(self, stmt, env):
        collection = self.eval_expr(stmt.list_expr, env)
        if not isinstance(collection, list):
            raise IparRuntimeError(
                "'for' loop needs a list to loop over.", stmt.line
            )
        for item in collection:
            env.set_var(stmt.item_name, item)
            try:
                for s in stmt.body:
                    self.exec_statement(s, env)
            except BreakSignal:
                break
            except ContinueSignal:
                continue

    def exec_DefineStatement(self, stmt, env):
        self.functions[stmt.name] = stmt

    def exec_GiveBackStatement(self, stmt, env):
        raise ReturnSignal(self.eval_expr(stmt.value, env))

    def exec_CallStatement(self, stmt, env):
        # Kept for backward compatibility if AST has it
        result = self.call_function(stmt.name, stmt.args, env, stmt.line)
        if stmt.store_var:
            env.set_var(stmt.store_var, result)

    def exec_AddToListStatement(self, stmt, env):
        lst = env.get_var(stmt.list_name, stmt.line)
        if not isinstance(lst, list):
            raise IparRuntimeError(
                f"'{stmt.list_name}' isn't a list, so I can't add to it.", stmt.line
            )
        lst.append(self.eval_expr(stmt.value, env))

    def exec_NoteStatement(self, stmt, env):
        pass

    def exec_ExpressionStatement(self, stmt, env):
        self.eval_expr(stmt.expr, env)

    def exec_BreakStatement(self, stmt, env):
        raise BreakSignal()

    def exec_ContinueStatement(self, stmt, env):
        raise ContinueSignal()

    def call_function(self, name, arg_exprs, caller_env, line):
        if name not in self.functions:
            raise IparRuntimeError(
                f"I don't know a function called '{name}'. Did you 'function' it?", line
            )
        func_def = self.functions[name]
        if len(arg_exprs) != len(func_def.params):
            raise IparRuntimeError(
                f"'{name}' expects {len(func_def.params)} value(s) but got "
                f"{len(arg_exprs)}.",
                line,
            )
        call_env = Environment(parent=self.global_env)
        for param, arg_expr in zip(func_def.params, arg_exprs):
            call_env.set_var(param, self.eval_expr(arg_expr, caller_env))
        try:
            for s in func_def.body:
                self.exec_statement(s, call_env)
        except ReturnSignal as r:
            return r.value
        return None

    # ---------- expression evaluation ----------

    def eval_expr(self, node, env):
        method = getattr(self, f"eval_{type(node).__name__}", None)
        if method is None:
            raise IparRuntimeError(
                f"Internal error: I don't know how to evaluate a "
                f"{type(node).__name__}."
            )
        return method(node, env)

    def eval_NumberLiteral(self, node, env):
        return node.value

    def eval_TextLiteral(self, node, env):
        return node.value

    def eval_BooleanLiteral(self, node, env):
        return node.value

    def eval_ListLiteral(self, node, env):
        return [self.eval_expr(item, env) for item in node.items]

    def eval_MapLiteral(self, node, env):
        res = {}
        for k_node, v_node in zip(node.keys, node.values):
            k = self.eval_expr(k_node, env)
            if not isinstance(k, str):
                raise IparRuntimeError("Map keys must be strings.", node.line)
            res[k] = self.eval_expr(v_node, env)
        return res

    def eval_VariableRef(self, node, env):
        return env.get_var(node.name, node.line)

    def eval_CallExpr(self, node, env):
        name_lower = node.name.lower()
        
        # Handle built-ins
        if name_lower in ("print", "show"):
            arg_vals = [self.eval_expr(arg, env) for arg in node.args]
            output_str = " ".join(self.stringify(val) for val in arg_vals)
            self.output_func(output_str)
            return None
            
        elif name_lower == "input":
            prompt = ""
            if node.args:
                prompt = self.stringify(self.eval_expr(node.args[0], env))
            ans = self.input_func(prompt)
            return self._parse_input_value(ans)
            
        elif name_lower == "length":
            if not node.args:
                raise IparRuntimeError("length() expects 1 argument.", node.line)
            val = self.eval_expr(node.args[0], env)
            if not isinstance(val, (str, list, dict)):
                raise IparRuntimeError("length() works on strings, lists, or maps.", node.line)
            return len(val)
            
        elif name_lower == "type":
            if not node.args:
                raise IparRuntimeError("type() expects 1 argument.", node.line)
            val = self.eval_expr(node.args[0], env)
            if isinstance(val, bool): return "boolean"
            if isinstance(val, (int, float)): return "number"
            if isinstance(val, str): return "string"
            if isinstance(val, list): return "list"
            if isinstance(val, dict): return "map"
            if val is None: return "null"
            return "unknown"

        elif name_lower == "readfile":
            if not node.args:
                raise IparRuntimeError("readfile() expects a file path argument.", node.line)
            path = self.eval_expr(node.args[0], env)
            if not isinstance(path, str):
                raise IparRuntimeError("readfile() file path must be a string.", node.line)
            try:
                import os
                if not os.path.exists(path):
                    raise FileNotFoundError()
                with open(path, "r", encoding="utf-8") as f:
                    return f.read()
            except Exception:
                raise IparRuntimeError(f"Could not read file: '{path}'", node.line)

        elif name_lower == "writefile":
            if len(node.args) < 2:
                raise IparRuntimeError("writefile() expects a path and a content string.", node.line)
            path = self.eval_expr(node.args[0], env)
            content = self.eval_expr(node.args[1], env)
            if not isinstance(path, str) or not isinstance(content, str):
                raise IparRuntimeError("writefile() path and content must be strings.", node.line)
            try:
                with open(path, "w", encoding="utf-8") as f:
                    f.write(content)
                return True
            except Exception:
                raise IparRuntimeError(f"Could not write to file: '{path}'", node.line)
            
        else:
            return self.call_function(node.name, node.args, env, node.line)

    def eval_UnaryOp(self, node, env):
        val = self.eval_expr(node.operand, env)
        if node.op == "not":
            self._require_bool(val, node.line, "'not'")
            return not val
        if node.op == "negative":
            if not isinstance(val, (int, float)) or isinstance(val, bool):
                raise IparRuntimeError("Negative sign needs a number.", node.line)
            return -val
        raise IparRuntimeError(f"Internal error: unknown unary op {node.op}", node.line)

    def eval_BinaryOp(self, node, env):
        op = node.op

        if op == "and":
            left = self.eval_expr(node.left, env)
            self._require_bool(left, node.line, "'and'")
            if not left:
                return False
            right = self.eval_expr(node.right, env)
            self._require_bool(right, node.line, "'and'")
            return right

        if op == "or":
            left = self.eval_expr(node.left, env)
            self._require_bool(left, node.line, "'or'")
            if left:
                return True
            right = self.eval_expr(node.right, env)
            self._require_bool(right, node.line, "'or'")
            return right

        left = self.eval_expr(node.left, env)
        right = self.eval_expr(node.right, env)

        if op == "equal":
            return left == right
        if op == "not_equal":
            return left != right

        if op in ("greater", "less", "at_least", "at_most"):
            self._require_numbers(left, right, node.line, "comparison")
            if op == "greater": return left > right
            if op == "less": return left < right
            if op == "at_least": return left >= right
            if op == "at_most": return left <= right

        if op in ("add", "subtract", "multiply", "divide", "modulo"):
            if op == "add":
                # String concatenation
                if isinstance(left, str) or isinstance(right, str):
                    return self.stringify(left) + self.stringify(right)
                self._require_numbers(left, right, node.line, "addition")
                return left + right
                
            self._require_numbers(left, right, node.line, op)
            if op == "subtract": return left - right
            if op == "multiply": return left * right
            if op == "divide":
                if right == 0:
                    raise IparRuntimeError("I can't divide by zero.", node.line)
                return left / right
            if op == "modulo":
                if right == 0:
                    raise IparRuntimeError("I can't divide by zero.", node.line)
                return left % right

        raise IparRuntimeError(f"Internal error: unknown operator {op}", node.line)

    # ---------- helpers ----------

    def _require_bool(self, value, line, what):
        if not isinstance(value, bool):
            raise IparRuntimeError(f"{what} needs a true or false value.", line)

    def _require_numbers(self, left, right, line, what):
        ok = (isinstance(left, (int, float)) and not isinstance(left, bool) and
              isinstance(right, (int, float)) and not isinstance(right, bool))
        if not ok:
            raise IparRuntimeError(f"'{what}' needs two numbers.", line)

    def _parse_input_value(self, raw):
        raw = raw.strip()
        if raw.lower() == "true":
            return True
        if raw.lower() == "false":
            return False
        if raw.lower() == "null" or raw.lower() == "none":
            return None
        try:
            return int(raw)
        except ValueError:
            pass
        try:
            return float(raw)
        except ValueError:
            pass
        return raw

    def stringify(self, value, quote_strings=False):
        if value is None:
            return "null"
        if isinstance(value, bool):
            return "true" if value else "false"
        if isinstance(value, str):
            return f'"{value}"' if quote_strings else value
        if isinstance(value, float):
            if value == int(value):
                return str(int(value))
            return str(value)
        if isinstance(value, list):
            return "[" + ", ".join(self.stringify(v, quote_strings=True) for v in value) + "]"
        if isinstance(value, dict):
            items = []
            for k, v in value.items():
                items.append(f'"{k}": {self.stringify(v, quote_strings=True)}')
            return "{" + ", ".join(items) + "}"
        return str(value)
