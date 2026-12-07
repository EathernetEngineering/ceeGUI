# ceeGUI
An immediate mode GUI library for C++ applications.
### SUBJECT TO FREQUENT BREAKING CHANGES AS THIS IS EARLY IN DEVELOPMENT

## Features
Widget based gui building

## Building
Configure the project:
```
cmake -S . -B build
```
Compile the library:
```
cmake --build build
```

## Usage
Add the library as a subdirectory to your CMakeLists.txt:
```
add_subdirectory(ceeGUI)
```
Then link to your application:
```
add_executable(example example.cpp)
target_link_libraries(example PRIVATE ceeGUI)
```

## Dependencies
- ceeCore
- GoogleTest (when building tests)

## License
GPL-3.0. See [COPYING](COPYING) for details.

