import sublime
import sublime_plugin
import os
import subprocess
import threading


GXX = "/opt/homebrew/bin/g++-15"
SYSROOT = "/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk"
FLAGS = ["-std=c++17", "-O2", "-DLOCAL", f"--sysroot={SYSROOT}"]


def compile(file_path, file_dir):
    sol = os.path.join(file_dir, "sol")
    result = subprocess.run(
        [GXX] + FLAGS + [file_path, "-o", sol],
        capture_output=True, text=True, cwd=file_dir
    )
    return result


class CpFileIoRunCommand(sublime_plugin.WindowCommand):
    """Cmd+B: compile, run with input.txt -> output.txt + error.txt"""

    def run(self):
        view = self.window.active_view()
        if not view or not view.file_name():
            return
        # Save before building
        if view.is_dirty():
            view.run_command("save")

        file_path = view.file_name()
        file_dir = os.path.dirname(file_path)
        panel = self.window.create_output_panel("exec")
        self.window.run_command("show_panel", {"panel": "output.exec"})

        def do():
            result = compile(file_path, file_dir)
            if result.returncode != 0:
                panel.run_command("append", {"characters": result.stderr or result.stdout})
                return

            sol = os.path.join(file_dir, "sol")
            input_file = os.path.join(file_dir, "input.txt")
            output_file = os.path.join(file_dir, "output.txt")
            error_file = os.path.join(file_dir, "error.txt")

            inp = ""
            if os.path.exists(input_file):
                with open(input_file) as f:
                    inp = f.read()

            run = subprocess.run(
                [sol], input=inp, capture_output=True, text=True,
                cwd=file_dir, timeout=5
            )

            with open(output_file, "w") as f:
                f.write(run.stdout)
            with open(error_file, "w") as f:
                f.write(run.stderr)

            panel.run_command("append", {"characters": "Done.\n"})

        threading.Thread(target=do).start()


class CpInteractiveRunCommand(sublime_plugin.WindowCommand):
    """Cmd+Shift+B: compile, run interactively in Terminus"""

    def run(self):
        view = self.window.active_view()
        if not view or not view.file_name():
            return
        if view.is_dirty():
            view.run_command("save")

        file_path = view.file_name()
        file_dir = os.path.dirname(file_path)

        cmd = (
            f'{GXX} -std=c++17 -O2 -DLOCAL '
            f'--sysroot={SYSROOT} "{file_path}" -o "{file_dir}/sol" '
            f'&& "{file_dir}/sol"'
        )

        self.window.run_command("terminus_open", {
            "shell_cmd": cmd,
            "cwd": file_dir,
            "title": "CP Interactive",
            "panel_name": "terminus",
            "auto_close": False,
        })
