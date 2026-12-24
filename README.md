# Huffman Compression System

## Project Overview
A Data Structures and Algorithms course project that implements Huffman Coding for lossless data compression and decompression using C++.

## Main Features
- Character frequency calculation.
- Huffman Tree construction.
- Huffman code generation.
- Text and file compression.
- File decompression.
- Binary bit packing and unpacking.
- Compression size analysis.

## Bonus Features

### Bonus 1: Recursive Compression
- Compresses files through multiple rounds.
- Stops when further compression is not beneficial.
- Restores the original file through recursive decompression.

### Bonus 2: Graphical User Interface (GUI)
- Developed using Python and Tkinter.
- File selection through a file browser.
- File compression and decompression buttons.
- Success and error messages.
- Integration with the C++ compression system.

## Data Structures and Concepts
- Linked List
- Binary Tree
- Maps
- Vectors
- Recursion
- File Handling
- Bit Manipulation
- Huffman Coding Algorithm

## Technologies Used
- C++
- Python
- Tkinter
- Visual Studio
- Git and GitHub

## How to Run

### Console Application
1. Download or clone the repository.
2. Open HuffmanProject.slnx using Visual Studio.
3. Select Debug and x64.
4. Build the project.
5. Run the application.
6. Select the required operation from the menu.

### Graphical User Interface
1. Install Python with Tkinter support.
2. Build the C++ project using Debug and x64.
3. Open the terminal inside the HuffmanProject folder.
4. Run:

       python gui.py

5. Select a file and choose Compress or Decompress.

## Testing
The following operations were successfully tested:
- Normal Compression and Decompression.
- Recursive Compression and Decompression.
- GUI Compression and Decompression.
- Binary comparison between original and restored test files.

The tested restored files matched their original files without data loss.

## Course
Data Structures and Algorithms

## Project Type
Academic Team Project
