import re

with open("tests/test_ipar.py", "r") as f:
    content = f.read()

# Replace any End function. or end function. with End.
content = re.sub(r"\bEnd function\b", "End", content)
content = re.sub(r"\bend function\b", "end", content)

with open("tests/test_ipar.py", "w") as f:
    f.write(content)

print("End function replacements completed.")
