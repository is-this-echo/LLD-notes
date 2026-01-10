# LLD interview notes

## How to run code:

For each folder, compile all the files and produce a single binary
in the bin folder inside the same directory. Execute the main.exe file.

Tasks.json setup in Vscode to compile multi-file projects:
tasks.json compilation args for gcc in lld folder,
this compiles everything and creates a single binary main.exe, just run that and check the output.

Just use ctrl + shift + B and then select compile with gcc

```
"args": [
"-g",
"-std=c++20",
"-Ofast",
"${fileDirname}\\*.cpp",
"-o",
"${fileDirname}\\bin\\main.exe"
]
```

## Notes on Design Patterns

### Behavioral design patterns

#### Visitor

> It's a behavioral design pattern that lets you separate algorithms from the objects on which they operate.

It allows adding new behaviors to existing class hierarchy without altering any existing code.

#### Strategy

> It's a behavioral design pattern that lets you define a family of algorithms, put each of them into a separate class, and make their objects interchangeable.

The original object, called context, holds a reference to a strategy object. The context delegates executing the behavior to the linked strategy object. In order to change the way the context performs its work, other objects may replace the currently linked strategy object with another one.
