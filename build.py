import sys
import subprocess
import os

def check_and_install_pyinstaller():
    try:
        import PyInstaller
    except ImportError:
        print("PyInstaller is not installed. Installing it via pip...")
        subprocess.check_call([sys.executable, "-m", "pip", "install", "pyinstaller"])

def build_executables():
    check_and_install_pyinstaller()
    
    import PyInstaller.__main__
    
    print("Building standalone 'ipar' executable...")
    PyInstaller.__main__.run([
        'ipar.py',
        '--onefile',
        '--name=ipar',
        '--clean'
    ])
    
    print("\nBuilding standalone 'ipm' executable...")
    PyInstaller.__main__.run([
        'ipm.py',
        '--onefile',
        '--name=ipm',
        '--clean'
    ])
    
    print("\nStandalone builds completed successfully!")
    print("Executables are located in the 'dist/' folder:")
    
    # List files in dist/
    if os.path.exists("dist"):
        print("dist/")
        for f in os.listdir("dist"):
            print(f"  - {f}")

if __name__ == "__main__":
    build_executables()
