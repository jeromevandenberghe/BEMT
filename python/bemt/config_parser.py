import bemt


def fill_cpp_struct(py_dict, cpp_obj):

    cpp_fields = {name for name in dir(cpp_obj) if not name.startswith("_")}

    for key, value in py_dict.items():

        if key not in cpp_fields:
            print(
                f"Warning: '{key}' not found in {type(cpp_obj).__name__}, Got {cpp_fields}."
            )
            continue

        setattr(cpp_obj, key, value)


def parse_config(pycfg):

    cppcfg = bemt.Config()

    fill_cpp_struct(pycfg.get("solver", {}), cppcfg.solver)
    fill_cpp_struct(pycfg.get("freestream", {}), cppcfg.freestream)
    fill_cpp_struct(pycfg.get("geometry", {}), cppcfg.geometry)
    fill_cpp_struct(pycfg.get("polars", {}), cppcfg.polars)
    fill_cpp_struct(pycfg.get("performance_map", {}), cppcfg.performance_map)
    fill_cpp_struct(pycfg.get("wake", {}), cppcfg.wake)

    return cppcfg