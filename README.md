## NBattery

Notifies if the battery is at 100%.

**Usage**

```bash
make
```

**Customization**

Change to a custom icon by uncommenting line 29 in `src/main.c` and commenting out line 27.
Then specify the path to the icon file in `src/res.rc` and recompile with `make`.
- The same goes for changing the title and description. Just change them in `src/res.rc`

```c
// change default icon 
// https://learn.microsoft.com/en-us/windows/win32/menurc/about-icons
// .hIcon = LoadIconW(NULL, NIIF_INFO),
// or use custom icon
.hIcon = LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(YOUR_AWESOME_ICON)),
```
