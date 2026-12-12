## NBattery

Notifies if the battery is at 100%.

**Usage**

```bash
cmake -S . -B build
cmake --build build
```

**Customization**

Change to a custom icon by uncommenting line 30 in `src/utils.c` and commenting out line 28.
Then specify the path to the icon file in `res/res.rc` and recompile with `cmake --build build`.
- The same goes for changing the title and description. Just change them in `res/res.rc`

```c
// change default icon 
// https://learn.microsoft.com/en-us/windows/win32/menurc/about-icons
// .hIcon = LoadIconW(NULL, NIIF_INFO),
// or use custom icon
.hIcon = LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(YOUR_AWESOME_ICON)),
```
