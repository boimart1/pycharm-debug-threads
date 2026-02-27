import debugpy
print("initializing debugpy")
# in_process_debug_adapter is required here, since otherwise debugpy would
# try to launch a Python subprocess using sys.executable; but here, sys.executable
# is noy python.exe!
debugpy.listen(("0.0.0.0", 5678), in_process_debug_adapter=True)
debugpy.wait_for_client()
debugpy.breakpoint()
print("debugpy initialized")

# pydevd also supports DAP:
# import pydevd
# pydevd.settrace(host="", port=5678, stdout_to_server=True, stderr_to_server=True, protocol="dap")


def fn(thread_id: str):
    # Step Over multiple statements is slower on the non-main thread
    a = 1 + 2
    b = a + 2
    print("Hello from", thread_id)
