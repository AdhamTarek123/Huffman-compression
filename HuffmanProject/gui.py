import tkinter as tk
from tkinter import filedialog, messagebox
import subprocess
from pathlib import Path
def select_file():
    filename = filedialog.askopenfilename()
    if filename:
        file_path.set(filename)
def run_huffman(mode):
    filename = file_path.get()

    if not filename:
        messagebox.showerror("Error", "Select a file first")
        return

    folder = Path(__file__).resolve().parent

    try:
        result = subprocess.run(
            [str(folder / "x64" / "Debug" / "HuffmanProject.exe"), mode, filename],
            cwd=str(folder),
            capture_output=True,
            text=True
        )

        if result.returncode == 0 and "error" not in result.stdout.lower():
            messagebox.showinfo("Success", result.stdout)
        else:
            messagebox.showerror(
                "Error", result.stderr or result.stdout
            )

    except Exception as e:
        messagebox.showerror("Error", str(e))


def compress_file():
    run_huffman("compress")


def decompress_file():
    run_huffman("decompress")
root = tk.Tk()
root.title("Huffman Compression System")
root.geometry("650x450")
root.configure(bg="#FFFFFF")

file_path = tk.StringVar()

tk.Label(
    root,
    text="HUFFMAN COMPRESSION",
    font=("Arial", 24, "bold"),
    bg="#FFFFFF",
    fg="black"
).pack(pady=30)

tk.Label(
    root,
    text="Select your file",
    font=("Arial", 16),
    bg="#FFFFFF",
    fg="black"
).pack(pady=10)

tk.Entry(
    root,
    textvariable=file_path,
    width=50
).pack(pady=10)

tk.Button(
    root,
    text="Browse File",
    command=select_file,
    width=20
).pack(pady=10)

tk.Button(
    root,
    text="Compress File",
    command=compress_file,
    width=20
).pack(pady=10)

tk.Button(
    root,
    text="Decompress File",
    command=decompress_file,
    width=20
).pack(pady=10)

tk.Button(
    root,
    text="Exit",
    command=root.destroy,
    width=20
).pack(pady=10)

root.mainloop()