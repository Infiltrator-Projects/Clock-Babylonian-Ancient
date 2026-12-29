# Source history

The baseline was [1.0.14 at 288088e68b82](https://github.com/Infiltrator-Projects/Clock-Babylonian-Ancient/tree/288088e68b82c1809fa984bc34c8c5da2d122972). The provider has been reimplemented in C++20. It retains the package name, display name, public clock ABI, resource paths and original reference and accuracy fixtures.

Build and package tooling follows [Clock-Solar](https://github.com/Infiltrator-Projects/Clock-Solar). The unchanged [Common pin](https://github.com/Infiltrator-Projects/Libraries/tree/d86d4861c71677421f9e2ce2eb9899d02f3164ed) provides the interface headers and host-side verification tools.

The private annual solar primitives in `src/solar.hpp` originate from the project’s [Clock-Indian-Ghati](https://github.com/Infiltrator-Projects/Clock-Indian-Ghati) C++20 implementation. The clock-specific rules are in `src/clock.hpp`.
