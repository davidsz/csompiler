![csompiler logo](csompiler.png)

# csompiler

Das ist my hobby C compiler project, where I learn about the compilation process, abstract syntax trees, intermediate representations, tokenization, grammars and other compiler related terms.

This is a C++ implementation of the book  "Nora Sandler - Writing a C Compiler". It supports all the mentioned features and data types of the book (including extra credit parts), and satisfy all the provided (1600+) test cases.

## Build and run the project
```
# Only for Mac OS
arch -x86_64 zsh

make
./build/csompiler
```

## Get and run auto tests
```
# Setup the test framework
git clone https://github.com/nlsandler/writing-a-c-compiler-tests.git
cd writing-a-c-compiler-tests
./test_compiler --check-setup

# Test this compiler
./test_compiler ../csompiler/build/csompiler --chapter 20 --extra-credit --failfast
```
