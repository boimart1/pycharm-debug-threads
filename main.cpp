#include <future>
#include <iostream>
#include <filesystem>
#include <thread>
#include <sstream>

#include <pybind11/embed.h>

namespace py = pybind11;

void init_python() {
    PyPreConfig pre_config;
    PyPreConfig_InitIsolatedConfig(&pre_config);
    Py_PreInitialize(&pre_config);

    PyConfig config;
    PyConfig_InitIsolatedConfig(&config);
    PyWideStringList_Append(&config.xoptions, L"-Xfrozen_modules=0");
    py::initialize_interpreter(&config, {}, {}, false);
    PyConfig_Clear(&config);

    py::module sysmod = py::module::import("sys");
    py::list syspath = sysmod.attr("path");
    syspath.insert(0, std::filesystem::canonical(".").string());

    py::module sitemod = py::module::import("site");
    py::object addsitedir = sitemod.attr("addsitedir");
    addsitedir(std::filesystem::canonical(".venv\\Lib\\site-packages").string());
}

std::string this_thread_id() {
    std::ostringstream oss;
    oss << std::this_thread::get_id();
    return oss.str();
}

int main() try {
    init_python();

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
