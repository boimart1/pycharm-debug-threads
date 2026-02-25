#include <future>
#include <iostream>
#include <filesystem>
#include <thread>
#include <sstream>

#include <pybind11/embed.h>
namespace py = pybind11;
void init_python_pybind11() {
    PyPreConfig pre_config;
    PyPreConfig_InitPythonConfig(&pre_config);
    Py_PreInitialize(&pre_config);

    PyConfig config;
    PyConfig_InitPythonConfig(&config);
    PyWideStringList_Append(&config.xoptions, L"-Xfrozen_modules=off");
    config.site_import = 0;
    py::initialize_interpreter(&config, {}, {}, false);

    auto sysmod = py::module::import("sys");
    py::list syspath = sysmod.attr("path");
    py::print(syspath);
    syspath.insert(0, std::filesystem::canonical(".").string());

    auto sitemod = py::module::import("site");
    auto addsitedir = sitemod.attr("addsitedir");
    addsitedir(".venv/Lib/site-packages");

    py::print(syspath);
}

std::string this_thread_id() {
    std::ostringstream oss;
    oss << std::this_thread::get_id();
    return oss.str();
}

int main() try {
    init_python_pybind11();

    auto foomod = py::module::import("foo");
    py::object fn = foomod.attr("fn");
    fn(this_thread_id());

    {
        py::gil_scoped_release gil_rel;
        std::async(std::launch::async, [&]{
            py::gil_scoped_acquire gil_acq;
            fn(this_thread_id());
        }).get();
    }

    fn(this_thread_id());
    
    return 0;
}
catch (const std::exception& e) {
    std::cerr << e.what();
    return 1;
}