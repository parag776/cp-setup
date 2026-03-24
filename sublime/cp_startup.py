import sublime
import sublime_plugin
import os


class CpAutoLayout(sublime_plugin.EventListener):
    def on_activated(self, view):
        window = view.window()
        if not window:
            return

        # Only run once per window
        if window.settings().get("cp_layout_done"):
            return

        folders = window.folders()
        if not folders:
            return

        folder = folders[0]
        input_path = os.path.join(folder, "input.txt")
        output_path = os.path.join(folder, "output.txt")

        if not os.path.exists(input_path) or not os.path.exists(output_path):
            return

        window.settings().set("cp_layout_done", True)

        # Layout: code left (65%), input top-right, output bottom-right
        window.set_layout({
            "cols": [0.0, 0.65, 1.0],
            "rows": [0.0, 0.5, 1.0],
            "cells": [
                [0, 0, 1, 2],  # left: code
                [1, 0, 2, 1],  # top-right: input
                [1, 1, 2, 2],  # bottom-right: output
            ]
        })

        # Open input.txt in top-right (group 1)
        v = window.open_file(input_path)
        window.set_view_index(v, 1, 0)

        # Open output.txt in bottom-right (group 2)
        v = window.open_file(output_path)
        window.set_view_index(v, 2, 0)

        # Open error.txt in bottom-right too (group 2)
        error_path = os.path.join(folder, "error.txt")
        if os.path.exists(error_path):
            v = window.open_file(error_path)
            window.set_view_index(v, 2, 0)
