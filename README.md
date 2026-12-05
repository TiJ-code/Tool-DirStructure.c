# Directory Structure Generator

A small command-line tool written in C for generating directory structures
from an XML template.

The program asks for a root directory and a list of modules. It then reads
the directory structure defined in `template.xml` and creates the
corresponding directories for every module.

The XML template is validated against a schema embedded directly into the
executable. The schema is not loaded from the filesystem at runtime.

# Goal

The main goal of this project is to learn C.

Instead of starting with a completely new project, I decided to build a
small and useful tool while learning how common filesystem, memory, and XML
operations are implemented in C.

The XML handling uses `libxml2`, and the project is built with CMake.

# Usage

```sh
./dir-structure
```

The program first asks for a root directory:

```text
Root dir:
> ./example
```

It then asks for the modules that should be created:

```text
Modules (exit: #END):
> core
> network
> client
> #END
```

The program prints each directory as it is created:

```text
Creating structure...
Created: ./example/core
Created: ./example/core/0_scripts
Created: ./example/core/1_notes
Created: ./example/core/2_exercises

Done!
```

## Template

The default template is `template.xml`, located next to the executable:

```xml
<?xml version="1.0" encoding="utf-8"?>
<structure version="1">
  <dirs name="!ROOT/!MODULES">
    <dir name="src"/>
    <dir name="include"/>
    <dir name="tests"/>
  </dirs>
</structure>
```

The `!ROOT` placeholder is replaced with the prompted root directory, while
`!MODULES` is replaced with the current module.

For example, the template above creates:

```text
example/
├── core/
│   ├── src/
│   ├── include/
│   └── tests/
├── network/
│   ├── src/
│   ├── include/
│   └── tests/
└── client/
    ├── src/
    ├── include/
    └── tests/
```

The template's `version` attribute selects the matching embedded schema.
The executable rejects template versions newer than the maximum version it
supports.

# Building

Build the project using CMake:

```sh
cmake -S . -B cmake-build -DCMAKE_BUILD_TYPE=Release
cmake --build cmake-build
```

The resulting statically linked executable is:

```text
cmake-build/dir-structure
```

Run the CMake tests with:

```sh
ctest --test-dir cmake-build --output-on-failure
```

Test scripts are auto-discovered from `tests/*.ctest` during CMake
configuration.

# Dependencies

This project uses:

- CMake
- A C23-compatible C compiler
- `libxml2`

# License

This project is licensed under the [Apache-2.0 License](LICENSE).
