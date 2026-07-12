import pytest
from ipar_lang import tokenize, Parser, Interpreter, run_source, format_code
from ipar_lang.errors import LexError, ParseError, IparRuntimeError

def run(source):
    outputs = []
    interp = Interpreter(
        input_func=lambda prompt="": "42",
        output_func=outputs.append
    )
    run_source(source, interp)
    return outputs, interp


# ================================================================
# Basic Types & Variables
# ================================================================

class TestBasicTypes:
    def test_types_and_assignment(self):
        output, interp = run("""
            Set x = 5
            Set name = "Ayush"
            Set isCool = True
            Set val = Null
            Show(x)
            Show(name)
            Show(isCool)
            Show(val)
        """)
        assert output == ["5", "Ayush", "true", "null"]


# ================================================================
# Arithmetic
# ================================================================

class TestArithmetic:
    def test_plus(self):
        output, _ = run("Show(5 + 3)")
        assert output == ["8"]

    def test_minus(self):
        output, _ = run("Show(10 - 4)")
        assert output == ["6"]

    def test_multiply(self):
        output, _ = run("Show(3 * 4)")
        assert output == ["12"]

    def test_divide(self):
        output, _ = run("Show(10 / 2)")
        assert output == ["5"]

    def test_modulo(self):
        output, _ = run("Show(10 % 3)")
        assert output == ["1"]

    def test_string_concat(self):
        output, _ = run('Show("Hello " + "World")')
        assert output == ["Hello World"]

    def test_divide_by_zero(self):
        with pytest.raises(IparRuntimeError, match="divide by zero"):
            run("Show(10 / 0)")


# ================================================================
# Comparisons
# ================================================================

class TestComparisons:
    @pytest.mark.parametrize(
        "expr,expected",
        [
            ("5 == 5", "true"),
            ("5 == 4", "false"),
            ("5 != 4", "true"),
            ("5 > 3", "true"),
            ("3 < 5", "true"),
            ("5 >= 5", "true"),
            ("5 <= 4", "false"),
            ('"Ayush" == "Ayush"', "true"),
            ('"Ayush" != "Nashik"', "true"),
        ],
    )
    def test_comparison(self, expr, expected):
        output, _ = run(f"Show({expr})")
        assert output == [expected]


# ================================================================
# Boolean Ops
# ================================================================

class TestBooleanOps:
    def test_and(self):
        output, _ = run("Show(True and False)")
        assert output == ["false"]

    def test_or(self):
        output, _ = run("Show(True or False)")
        assert output == ["true"]

    def test_not(self):
        output, _ = run("Show(not True)")
        assert output == ["false"]


# ================================================================
# Conditionals
# ================================================================

class TestConditionals:
    def test_if_else(self):
        output, _ = run("""
            Set x = 10
            If x > 5
                Show("big")
            Else
                Show("small")
            End
        """)
        assert output == ["big"]

    def test_elseif(self):
        output, _ = run("""
            Set score = 85
            If score >= 90
                Show("A")
            ElseIf score >= 80
                Show("B")
            Else
                Show("C")
            End
        """)
        assert output == ["B"]


# ================================================================
# Loops
# ================================================================

class TestLoops:
    def test_while(self):
        output, _ = run("""
            Set i = 0
            While i < 3
                Set i = i + 1
                Show(i)
            End
        """)
        assert output == ["1", "2", "3"]

    def test_for(self):
        output, _ = run("""
            Set list = [10, 20, 30]
            For item in list
                Show(item)
            End
        """)
        assert output == ["10", "20", "30"]

    def test_break(self):
        output, _ = run("""
            Set i = 0
            While True
                Set i = i + 1
                If i == 3
                    Break
                End
                Show(i)
            End
        """)
        assert output == ["1", "2"]

    def test_continue(self):
        output, _ = run("""
            Set i = 0
            While i < 4
                Set i = i + 1
                If i == 2
                    Continue
                End
                Show(i)
            End
        """)
        assert output == ["1", "3", "4"]


# ================================================================
# Functions & Recursion
# ================================================================

class TestFunctions:
    def test_basic_function(self):
        output, _ = run("""
            Function Add(a, b)
                Return a + b
            End
            Set r = Add(10, 20)
            Show(r)
        """)
        assert output == ["30"]

    def test_recursion(self):
        output, _ = run("""
            Function factorial(n)
                If n <= 1
                    Return 1
                End
                Return n * factorial(n - 1)
            End
            Show(factorial(5))
        """)
        assert output == ["120"]


# ================================================================
# Maps / Objects
# ================================================================

class TestMaps:
    def test_map_literal(self):
        output, _ = run("""
            Set person = {"name": "Ayush", "age": 22}
            Show(person)
        """)
        assert output == ['{"name": "Ayush", "age": 22}']


# ================================================================
# Built-in Functions
# ================================================================

class TestBuiltins:
    def test_length(self):
        output, _ = run("""
            Show(length("Ayush"))
            Show(length([1, 2, 3]))
        """)
        assert output == ["5", "3"]

    def test_type(self):
        output, _ = run("""
            Show(type("Ayush"))
            Show(type(10))
            Show(type(True))
            Show(type([1]))
            Show(type({"a":1}))
            Show(type(Null))
        """)
        assert output == ["string", "number", "boolean", "list", "map", "null"]

    def test_file_io(self):
        import tempfile
        import os
        with tempfile.NamedTemporaryFile(suffix=".txt", delete=False) as f:
            temp_path = f.name
        try:
            output, _ = run(f"""
                Set success = writefile("{temp_path}", "Hello IPAR File IO")
                Show(success)
                Set text = readfile("{temp_path}")
                Show(text)
            """)
            assert output == ["true", "Hello IPAR File IO"]
        finally:
            if os.path.exists(temp_path):
                os.remove(temp_path)


# ================================================================
# Formatter
# ================================================================

class TestFormatter:
    def test_formatter(self):
        raw = 'set x = 5\nif x > 2\nshow("yes")\nend'
        formatted = format_code(raw)
        expected = (
            "Set x = 5\n"
            "If x > 2\n"
            "    Show(\"yes\")\n"
            "End\n"
        )
        assert formatted == expected


# ================================================================
# Package Manager (IPM)
# ================================================================

class TestIpm:
    def test_ipm_init_and_install(self):
        import shutil
        import tempfile
        import os
        import sys

        tmpdir = tempfile.mkdtemp()
        orig_cwd = os.getcwd()
        try:
            os.chdir(tmpdir)
            from ipar_lang.ipm import init_package, install_package, run_package
            
            # 1. Initialize
            init_package()
            assert os.path.exists("ipm.json")
            
            # 2. Install math and utils
            install_package("math")
            install_package("utils")
            assert os.path.exists("ipm_packages/math.ipar")
            assert os.path.exists("ipm_packages/utils.ipar")
            
            # 3. Create simple main file
            with open("main.ipar", "w") as f:
                f.write("""
                    Set x = 5
                    Show(square(x))
                """)
                
            # 4. Run
            outputs = []
            orig_stdout = sys.stdout
            class Capturer:
                def write(self, data):
                    outputs.append(data)
                def flush(self):
                    pass
            sys.stdout = Capturer()
            try:
                run_package()
            finally:
                sys.stdout = orig_stdout
                
            output_str = "".join(outputs).strip()
            assert output_str == "25"
        finally:
            os.chdir(orig_cwd)
            shutil.rmtree(tmpdir)
