# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

Electrical Calculator ("ecalc"): a small Qt Widgets desktop app (GPL) for parallel resistance, Ohm's law, power and voltage divider calculations. Single window, no tests, no lint config.

## Repository

Git repository hosted on GitHub at https://github.com/syzygy702/ecalc (remote `origin`, default branch `main`). Use the `gh` CLI for GitHub operations. `.gitignore` excludes Qt Creator and QML build/user files.

## Build

qmake project (`ecalc.pro`). The Qt Creator config targets **Qt 6.12.0 MinGW 64-bit**, with shadow builds in `..\build-ecalc-<kit>-<config>`. Build from the command line with MSVC and nmake. Use an "x64 Native Tools Command Prompt for VS" (or run `vcvars64.bat` first), and put the Qt MSVC kit's `bin` directory (e.g. `Qt\6.12.0\msvc2022_64\bin`) on PATH:

```
mkdir ..\build-ecalc && cd ..\build-ecalc
qmake ..\ecalc\ecalc.pro CONFIG+=release
nmake
```

On Windows, `nmake install` copies the binary to the hard-coded `D:/Projects/ecalc/build/Qt-<ver>/{msvc|mingw}[_64]` (`WININSTALLDIR` in `ecalc.pro`). The Windows icon comes from `qreplus.rc` -> `ecalc.ico`. The `.qrc` resources (`images/*.png`) are used by the `.ui` file. The `.dia`/`.xcf` files are the source art for those PNGs.

## Architecture

All the logic is in `MainWindow` (`mainwindow.cpp`). The layout is in `mainwindow.ui` (Qt Designer).

- **Shared fields:** each calculation reads and writes a shared set of `QLineEdit`s: `eR1`, `eR2`, `eReplus` (also used as R for Ohm's law), `eU` (also the divider's Uout), `eI`, `eUin`. Each button computes one field from the others.
- **Auto-connected slots:** buttons are wired by name through `on_<objectName>_clicked`, so renaming a widget in the `.ui` file means renaming its slot too. The exception is `btnQt`, which is connected to `aboutQt` by hand.
- **Slot pattern:** each slot reads its inputs with `readValue()`, checks the domain (`checkDividerRatio()`, parallel R < R1), then writes the answer with `showResult()`. `readValue()` and `showResult()` show their own errors and return false. `showResult()` rejects non-finite results.
- **Numbers and locale:** `main.cpp` sets the default locale to C with group separators turned off. `DecimalValidator` turns `,` into `.` so that users with a comma decimal separator (for example Hungarian) don't get silent zeros. Always parse with `QLocale().toDouble` to stay consistent with this. Output uses `formatValue()`, which gives 10 significant digits (`'g'`).
- **Power:** `btnP` picks its formula from whichever of U and I is empty. If U, I and R are all filled in, it uses U·I and warns when they disagree with R.
- **Version:** stored in the `MainWindow::Version` enum (`mainwindow.h`) and shown in the About box. Every change must bump it:
  - Each bug fix: increment `VerPatch`.
  - Each new feature: increment `VerMinor` and reset `VerPatch` to 0.
- **Settings:** window geometry is saved with `QSettings` (org "Weszta-T", app "ecalc"). The window is always on top.
