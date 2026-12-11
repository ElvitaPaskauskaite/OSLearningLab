# Setup

You need three things: a C compiler, `make` and `git`. Pick your system.

## macOS

```
xcode-select --install      # installs clang (as gcc), make and git
gcc --version               # check it worked
```

Everything in this course runs natively on macOS. (The one thing macOS lacks,
unnamed POSIX semaphores, is why chapter 05 has you build your own.)

## Linux (Ubuntu / Debian)

```
sudo apt update && sudo apt install -y build-essential git
```

## Windows

Use **WSL** (Windows Subsystem for Linux). In PowerShell as administrator:

```
wsl --install
```

Restart, open "Ubuntu" from the Start menu, then follow the Linux steps above.
Keep your files inside the Linux home folder (`~`), not on `C:`.

## No install: GitHub Codespaces

On the repo page click **Code → Codespaces → Create codespace**. A ready-made Linux
environment opens in your browser with everything installed (this repo includes a
`.devcontainer` that sets it up). Free accounts get a monthly allowance; students get more
with the GitHub Student Developer Pack.

## Get the code

```
git clone https://github.com/ElvitaPaskauskaite/OSLearningLab.git
cd OSLearningLab
make
```

If `make` finishes without errors, you're ready. Start with [LEARNING_PATH.md](LEARNING_PATH.md).

## Editing code in the terminal (vim basics)

```
vim exercises/pointers.c
```

| Keys | Action |
|---|---|
| `i` | start typing (insert mode) |
| `Esc` | stop typing (normal mode) |
| `:w` then Enter | save |
| `:q` then Enter | quit (`:wq` saves and quits, `:q!` quits without saving) |
| `/word` then Enter | search |
| `u` | undo |

Prefer a graphical editor? VS Code works well. Edit there, but run `make` from the terminal.

## Finding memory bugs

Build a chapter with AddressSanitizer to catch use-after-free, leaks and out-of-bounds access:

```
make clean
make check CFLAGS="-Wall -Wextra -std=gnu11 -g -Iinclude -Itests -fsanitize=address"
```
