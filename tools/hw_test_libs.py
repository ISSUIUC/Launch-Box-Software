from pathlib import Path

Import("env")

ENV_TO_HW_TEST_DIR = {
    "hw_test_receiver": "HW_Test_Receiver",
    "hw_test_control_center": "HW_Test_Control_Center",
}

pioenv = env["PIOENV"]
if pioenv not in ENV_TO_HW_TEST_DIR:
    raise ValueError(f"Unsupported environment for hw_test_libs.py: {pioenv}")

project_dir = Path(env.subst("$PROJECT_DIR")).resolve()
root_lib_dir = (project_dir / "lib").resolve()
hw_test_lib_dir = str((project_dir / "src" / ENV_TO_HW_TEST_DIR[pioenv] / "lib").resolve())

# Each HW_Test target carries its own vendored libraries under src/<HW_Test_Dir>/lib;
# replace the root lib/ entry so PlatformIO's LDF resolves HW_Test's APIs instead of the main target's.
env["LIBSOURCE_DIRS"] = [
    hw_test_lib_dir if Path(env.subst(d)).resolve() == root_lib_dir else d
    for d in env.get("LIBSOURCE_DIRS", [])
]
