# Common C library

## Conan
Use Conan to install external dependencies
and generate the files that CMake needs to find this library and build our projects.

Install conan CLI tool:
```bash
sudo apt install pipx
pipx install conan
conan --version
```

Besides the conanfile.txt, we need a Conan profile to build our project.
that's single time for the system (not for per project).
You can check it later: /home/alex/.conan2/profiles/default.
```bash
conan profile detect --force
conan profile path default
```

## Build (Linux)

Debug:

```bash
mkdir debug
cd debug
conan install .. --output-folder . --build=missing -s build_type=Debug
cmake .. -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=DEBUG
cmake --build .
ctest
```

Release:

```bash
mkdir release
cd release
conan install .. --output-folder . --build=missing -s build_type=Release
cmake .. -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=RELEASE
cmake --build .
ctest
```

Add `-DBUILD_TESTS=OFF` to avoid building tests.

To run tests in parallel:
```bash
ctest -j 4
```

## Build (Windows)

Debug:
```bash
cmake .. -G "Visual Studio 18 2026" -DCMAKE_BUILD_TYPE=DEBUG
cmake --build . --config Debug
ctest -C Debug
```

Release:
```bash
cmake .. -G "Visual Studio 18 2026" -DCMAKE_BUILD_TYPE=RELEASE
cmake --build . --config Release
ctest -C Release
```


## Clean

Preview exactly what would be removed:
```bash
git clean -ndx
```
Actually, clean:
```bash
git clean -fdx
```

Alternatively, by hand,
remove the build folders and the Conan/CMake files generated in the project root
(all of them are already .gitignored, so nothing tracked is deleted):

```bash
rm -rf debug release build Testing .cache
rm -f compile_commands.json
rm -f conan_toolchain.cmake conandeps_legacy.cmake cmakedeps_macros.cmake
rm -f conanbuildenv-*.sh deactivate_conanbuildenv-*.sh conanrunenv-*.sh deactivate_conanrunenv-*.sh
rm -f conanbuild.sh conanrun.sh deactivate_conanbuild.sh deactivate_conanrun.sh
rm -f unity-*.cmake CMakePresets.json CMakeUserPresets.json
```


## TODO:

- stream: foreach, map, filter, reduce
- example: calculator, polish-notation
- example: http server
- example: http client
- example: ast, json, arithmetic
