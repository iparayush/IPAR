"""AST node definitions for IPAR. Plain data classes, no behaviour."""


# ---------- Expressions ----------

class NumberLiteral:
    def __init__(self, value, line):
        self.value = value
        self.line = line


class TextLiteral:
    def __init__(self, value, line):
        self.value = value
        self.line = line


class BooleanLiteral:
    def __init__(self, value, line):
        self.value = value
        self.line = line


class ListLiteral:
    def __init__(self, items, line):
        self.items = items
        self.line = line


class VariableRef:
    def __init__(self, name, line):
        self.name = name
        self.line = line


class BinaryOp:
    def __init__(self, op, left, right, line):
        self.op = op
        self.left = left
        self.right = right
        self.line = line


class UnaryOp:
    def __init__(self, op, operand, line):
        self.op = op
        self.operand = operand
        self.line = line


class LengthOfExpr:
    """Stretch goal: 'the length of NAME'."""
    def __init__(self, operand, line):
        self.operand = operand
        self.line = line


class JoinedWithOp:
    """Stretch goal: 'NAME joined with VALUE'."""
    def __init__(self, left, right, line):
        self.left = left
        self.right = right
        self.line = line


# ---------- Statements ----------

class SetStatement:
    def __init__(self, name, value, line):
        self.name = name
        self.value = value
        self.line = line


class IncreaseStatement:
    def __init__(self, name, value, line):
        self.name = name
        self.value = value
        self.line = line


class DecreaseStatement:
    def __init__(self, name, value, line):
        self.name = name
        self.value = value
        self.line = line


class ShowStatement:
    def __init__(self, value, line):
        self.value = value
        self.line = line


class AskStatement:
    def __init__(self, name, line):
        self.name = name
        self.line = line


class OtherwiseIfClause:
    """Stretch goal: data holder for an else-if branch."""
    def __init__(self, condition, body, line):
        self.condition = condition
        self.body = body
        self.line = line


class IfStatement:
    def __init__(self, condition, then_body, else_body, line,
                 otherwise_if_clauses=None):
        self.condition = condition
        self.then_body = then_body
        self.else_body = else_body
        self.line = line
        self.otherwise_if_clauses = otherwise_if_clauses or []


class WhileStatement:
    def __init__(self, condition, body, line):
        self.condition = condition
        self.body = body
        self.line = line


class RepeatStatement:
    def __init__(self, count, body, line):
        self.count = count
        self.body = body
        self.line = line


class ForEachStatement:
    def __init__(self, item_name, list_expr, body, line):
        self.item_name = item_name
        self.list_expr = list_expr
        self.body = body
        self.line = line


class DefineStatement:
    def __init__(self, name, params, body, line):
        self.name = name
        self.params = params
        self.body = body
        self.line = line


class GiveBackStatement:
    def __init__(self, value, line):
        self.value = value
        self.line = line


class CallStatement:
    def __init__(self, name, args, store_var, line):
        self.name = name
        self.args = args
        self.store_var = store_var
        self.line = line


class AddToListStatement:
    def __init__(self, list_name, value, line):
        self.list_name = list_name
        self.value = value
        self.line = line


class NoteStatement:
    def __init__(self, comment_text, line):
        self.comment_text = comment_text
        self.line = line


class MapLiteral:
    def __init__(self, keys, values, line):
        self.keys = keys
        self.values = values
        self.line = line


class ExpressionStatement:
    def __init__(self, expr, line):
        self.expr = expr
        self.line = line


class CallExpr:
    def __init__(self, name, args, line):
        self.name = name
        self.args = args
        self.line = line


class BreakStatement:
    def __init__(self, line):
        self.line = line


class ContinueStatement:
    def __init__(self, line):
        self.line = line
