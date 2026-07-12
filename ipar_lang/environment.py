from .errors import IparRuntimeError

class Environment:
    def __init__(self, parent=None):
        self.vars = {}
        self.parent = parent

    def get_var(self, name, line=None):
        env = self
        while env is not None:
            if name in env.vars:
                return env.vars[name]
            env = env.parent
        raise IparRuntimeError(
            f"I don't know what '{name}' is. Try 'Set {name} to ...' first.", line
        )

    def set_var(self, name, value):
        """Always creates/overwrites in the current (innermost) scope."""
        self.vars[name] = value

    def update_var(self, name, value, line=None):
        """Finds the scope the variable already lives in and updates it there."""
        env = self
        while env is not None:
            if name in env.vars:
                env.vars[name] = value
                return
            env = env.parent
        raise IparRuntimeError(
            f"I don't know what '{name}' is. Try 'Set {name} to ...' first.", line
        )
