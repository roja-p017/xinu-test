# For building

```bash
./build.sh
```

This should print `-e      Linking xinu.elf` at the end

# For running

```bash
./run.sh
```

This will run XINU in QEMU virtual machine. 
This will present a console, so you can use the shell application for executing code.

To exit, press `Ctrl+a x`

# For adding new application code

1. Create a file in `ext_apps` directory: `example_app.c`
2. Adds this file to `Makerules` file in the `ext_apps` directory in `C_FILES` make variable
3. Add corresponding app_entry in `xsh_app.c` in `ext_apps` directory:
    1. App entry follows the following format: `{ "app_name", app_function }`
    2. App name will be used to call the app from shell
    3. App function should have `void app_function(void)` function signature
4. Once this is done, add `app_function` to `ext_app.h` in the `ext_apps` directory
