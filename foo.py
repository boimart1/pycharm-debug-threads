try:
    import pydevd_pycharm
    print("initializing pydevd_pycharm")
    pydevd_pycharm.settrace(host="localhost", port=5678, stdout_to_server=True, stderr_to_server=True)
    print("pydevd_pycharm initialized")
except ImportError:
    import pydevd
    print("initializing pydevd")
    pydevd.settrace(host="localhost", port=5678, stdout_to_server=True, stderr_to_server=True, protocol="dap")
    print("pydevd initialized")


def fn(thread_id: str):
    # pydevd_pycharm.settrace(trace_only_current_thread=True)
    print("Hello from", thread_id)
