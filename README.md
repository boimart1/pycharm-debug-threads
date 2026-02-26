# Native multithreading pydevd-pycharm breakpoint issue

This is a simple demo project demonstrating an issue with pydevd-pycharm.

When pydevd-pycharm is initialized from one system thread, breakpoints will only be hit
on that same system thread. If another system thread is created (either from an extension
module or from the C/C++ program embedding the Python interpreter), and Python code
is called from that system thread, then Python breakpoints are not hit in that thread.

This issue does not exist with pydevd.

## Setup

This project uses cmake, so can be adapted most reasonable environments, given sufficient
knowledge of cmake.

Some code in main.cpp assumes this is a Windows system. (I do not know if this issue exists
on non-Windows systems.)

The commands I use are as follows.

```sh
# Setup the venv with uv
$ uv sync [--python <ver>]
$ .venv\Scripts\activate.bat

# setup vcvars
# - only when building with MSVC.
# - the path depends on your Visual Studio install location.
$ pushd "C:\Program Files\Microsoft Visual Studio\2022\Preview\VC\Auxiliary\Build"
$ vcvarsall x64
$ popd

# configure project
# - the venv must be active for pybind11 to find the
#   correct Python version.
# - any generator may be used; I prefer Ninja+MSVC.
$ cmake -S . -B build -G Ninja [--fresh]

# build demo
$ cmake --build build

# run demo
# - the appropriate python3xx.dll must be on PATH.
$ build\demo.exe
```

## Demo - PyCharm

To execute the demo, configure and execute a Python Debug Server in Pycharm (Pro version only),
using host "localhost" and port "5678". Set a breakpoint in foo.py in the body of `fn()`.
Then build and run the demo program as described above.

The breakpoint is expected to be hit three times, with the same thread ID
for the first and third hits (main thread), and a different one for the second hit
(`std::async` thread).

The breakpoint is hit only twice, both times with the same thread ID.

As a workaround, a call to `pydevd_pycharm.settrace()` may be
inserted at the beginning of the function.


## Demo - VS Code + pydevd

With a few changes, this demo can demonstrate the working behavior with pydevd.

In pyproject.toml, replace the `pydevd-pycharm` requirement with
the `pydevd` requirement.

Open this directory with VS Code, and debug the "Python Remote Listen"
launch configuration. Set a breakpoint in foo.py in the body of `fn()`.
Then build and run the demo program as described above.

The breakpoint is hit all three times.
