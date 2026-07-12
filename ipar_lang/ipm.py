import os
import sys
import json
from .interpreter import Interpreter
from .lexer import tokenize
from .parser import Parser
from .errors import IparError

# Predefined standard mock packages for demonstration
MOCK_REGISTRY = {
    "math": """Note Handy math helper library

Function square(x)
    Return x * x
End

Function absolute(x)
    If x < 0
        Return -1 * x
    End
    Return x
End
""",
    "utils": """Note Utility helpers

Function max(a, b)
    If a > b
        Return a
    End
    Return b
End

Function min(a, b)
    If a < b
        Return a
    End
    Return b
End
"""
}

def init_package():
    print("Initializing a new IPAR package...")
    name = os.path.basename(os.getcwd()) or "my_package"
    manifest = {
        "name": name,
        "version": "1.0.0",
        "description": "An IPAR package",
        "entry": "main.ipar",
        "dependencies": {}
    }
    
    with open("ipm.json", "w") as f:
        json.dump(manifest, f, indent=4)
    
    # Also create the main entry file if it doesn't exist
    if not os.path.exists("main.ipar"):
        with open("main.ipar", "w") as f:
            f.write("Note Main entry point for IPAR package.\nShow the text Hello from package.\n")
            
    print("Created ipm.json and main.ipar successfully.")

def install_package(pkg_name=None):
    if not os.path.exists("ipm.json"):
        print("Error: No ipm.json found. Run 'ipm init' first.")
        sys.exit(1)
        
    with open("ipm.json", "r") as f:
        manifest = json.load(f)
        
    os.makedirs("ipm_packages", exist_ok=True)
    
    if pkg_name:
        # Install specific package
        if pkg_name not in MOCK_REGISTRY:
            print(f"Error: Package '{pkg_name}' not found in registry.")
            print("Available packages: " + ", ".join(MOCK_REGISTRY.keys()))
            sys.exit(1)
            
        print(f"Installing '{pkg_name}'...")
        with open(os.path.join("ipm_packages", f"{pkg_name}.ipar"), "w") as f_pkg:
            f_pkg.write(MOCK_REGISTRY[pkg_name])
            
        manifest.setdefault("dependencies", {})[pkg_name] = "latest"
        with open("ipm.json", "w") as f:
            json.dump(manifest, f, indent=4)
        print(f"Successfully installed '{pkg_name}' and updated ipm.json.")
    else:
        # Install all dependencies listed in ipm.json
        deps = manifest.get("dependencies", {})
        if not deps:
            print("No dependencies to install.")
            return
            
        for dep in deps:
            if dep in MOCK_REGISTRY:
                print(f"Installing '{dep}'...")
                with open(os.path.join("ipm_packages", f"{dep}.ipar"), "w") as f_pkg:
                    f_pkg.write(MOCK_REGISTRY[dep])
            else:
                print(f"Warning: Package '{dep}' not found in registry.")
        print("All dependencies installed.")

def run_package():
    if not os.path.exists("ipm.json"):
        print("Error: No ipm.json found. Run 'ipm init' first.")
        sys.exit(1)
        
    with open("ipm.json", "r") as f:
        manifest = json.load(f)
        
    entry = manifest.get("entry", "main.ipar")
    if not os.path.exists(entry):
        print(f"Error: Entry file '{entry}' not found.")
        sys.exit(1)
        
    # Instantiate interpreter
    interpreter = Interpreter()
    
    # Pre-load all packages in ipm_packages/
    if os.path.exists("ipm_packages"):
        for file in sorted(os.listdir("ipm_packages")):
            if file.endswith(".ipar"):
                path = os.path.join("ipm_packages", file)
                try:
                    with open(path, "r") as f:
                        source = f.read()
                    tokens = tokenize(source)
                    program = Parser(tokens).parse_program()
                    interpreter.run(program)
                except IparError as e:
                    print(f"IPAR error in dependency '{file}': {e}")
                    sys.exit(1)
                    
    # Now run the entrypoint script
    try:
        with open(entry, "r") as f:
            source = f.read()
        tokens = tokenize(source)
        program = Parser(tokens).parse_program()
        interpreter.run(program)
    except IparError as e:
        print(f"IPAR error: {e}")
        sys.exit(1)

def main():
    if len(sys.argv) < 2:
        print("IPM — IPAR Package Manager")
        print("Usage:")
        print("  ipm init                  - Bootstrap a new package")
        print("  ipm install               - Install all dependencies")
        print("  ipm install <package>     - Install a specific package (e.g. math, utils)")
        print("  ipm run                   - Run the package entrypoint")
        sys.exit(0)
        
    cmd = sys.argv[1].lower()
    if cmd == "init":
        init_package()
    elif cmd == "install":
        pkg = sys.argv[2] if len(sys.argv) > 2 else None
        install_package(pkg)
    elif cmd == "run":
        run_package()
    else:
        print(f"Unknown command: '{cmd}'")
        sys.exit(1)

if __name__ == "__main__":
    main()
