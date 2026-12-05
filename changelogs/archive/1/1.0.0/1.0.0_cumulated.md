## CLI
- fixed template discovery in configured build output directories
- fixed static linking and continuous-integration build warnings
- removed Makefile-based build configuration
- refactored the project structure into dedicated src and include directories
- refactored the build system from direct Makefile compilation to CMake
- refactored schema validation into dedicated implementation modules
- refactored the application into focused source modules
- refactored directory and module state into dedicated project abstractions
- refactored XML document access behind an XmlTemplate abstraction
- refactored filesystem results into explicit directory status values
- refactored reusable file-building operations
- refactored the template root element to align with the Rust implementation
- added a self-defined schema format for XML templates
- added schema validation built into the executable
- added required and value-constrained attribute validation
- added explicit child element and occurrence validation
- added template schema version selection
- added an application configuration abstraction
- added dynamic module storage without a fixed module limit
- added XML template validation
- added progress feedback for each created directory
- added relative, nested, and absolute root paths
- added relative, nested, and absolute module paths
- added recursive creation of nested directory paths


