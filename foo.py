import pydevd_pycharm
pydevd_pycharm.settrace("localhost", 5678)

print("pydevd_pycharm init'd")

def fn(thread_id: str):
    # pydevd_pycharm.settrace(trace_only_current_thread=True)
    print("Hello from", thread_id)
