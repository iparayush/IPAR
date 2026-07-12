from setuptools import setup, find_packages

setup(
    name="ipar",
    version="1.0.0",
    description="The IPAR Programming Language — write code in plain English sentences",
    author="IPAR Authors",
    packages=find_packages(),
    install_requires=[],
    entry_points={
        "console_scripts": [
            "ipar = ipar_lang.cli:main",
            "ipm = ipar_lang.ipm:main",
        ]
    },
    classifiers=[
        "Programming Language :: Python :: 3",
        "License :: OSI Approved :: MIT License",
        "Operating System :: OS Independent",
    ],
    python_requires=">=3.7",
)
