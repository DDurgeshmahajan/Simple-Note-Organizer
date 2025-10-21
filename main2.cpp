```python
/*
Author: Durgesh Mahajan
Date: 2023-10-05 18:30:00
Project: Simple Note Organizer
*/

import tkinter as tk
from tkinter import messagebox
import json

class NoteOrganizer:
    def __init__(self, root):
        self.root = root
        self.root.title("Note Organizer")
        self.root.geometry("400x500")

        self.notes = {}
        self.load_notes()

        self.current_category = tk.StringVar()
        self.current_note = tk.StringVar()

        self.frame = tk.Frame(self.root)
        self.frame.pack(pady=20)

        self.category_label = tk.Label(self.frame, text="Category:")
        self.category_label.grid(row=0, column=0, padx=10, pady=5)
        self.category_entry = tk.Entry(self.frame, textvariable=self.current_category)
        self.category_entry.grid(row=0, column=1, padx=10, pady=5)

        self.note_label = tk.Label(self.frame, text="Note:")
        self.note_label.grid(row=1, column=0, padx=10, pady=5)
        self.note_entry = tk.Entry(self.frame, textvariable=self.current_note)
        self.note_entry.grid(row=1, column=1, padx=10, pady=5)

        self.add_button = tk.Button(self.root, text="Add Note", command=self.add_note)
        self.add_button.pack(pady=5)

        self.edit_button = tk.Button(self.root, text="Edit Note", command=self.edit_note)
        self.edit_button.pack(pady=5)

        self.delete_button = tk.Button(self.root, text="Delete Note", command=self.delete_note)
        self.delete_button.pack(pady=5)

        self.listbox = tk.Listbox(self.root, width=50, height=15)
        self.listbox.pack(pady=20)
        self.listbox.bind('<<ListboxSelect>>', self.on_select)

        self.update_listbox()
    
    def update_listbox(self):
        self.listbox.delete(0, tk.END)
        for category, notes in self.notes.items():
            for note in notes:
                self.listbox.insert(tk.END, f"{category}: {note}")

    def add_note(self):
        category = self.current_category.get().strip()
        note = self.current_note.get().strip()
        if category and note:
            if category not in self.notes:
                self.notes[category] = []
            self.notes[category].append(note)
            self.save_notes()
            self.update_listbox()
            self.current_category.set("")
            self.current_note.set("")
        else:
            messagebox.showwarning("Input Error", "Category and Note cannot be empty.")

    def edit_note(self):
        selected_index = self.listbox.curselection()
        if selected_index:
            old_text = self.listbox.get(selected_index).split(": ", 1)
            old_category, old_note = old_text[0], old_text[1]
            new_category = self.current_category.get().strip()
            new_note = self.current_note.get().strip()
            if new_category and new_note:
                if old_category in self.notes:
                    self.notes[old_category].remove(old_note)
                    if not self.notes[old_category]:
                        del self.notes[old_category]
                if new_category not in self.notes:
                    self.notes[new_category] = []
                self.notes[new_category].append(new_note)
                self.save_notes()
                self.update_listbox()
                self.current_category.set("")
                self.current_note.set("")
            else:
                messagebox.showwarning("Input Error", "Category and Note cannot be empty.")
        else:
            messagebox.showwarning("Selection Error", "Please select a note to edit.")

    def delete_note(self):
        selected_index = self.listbox.curselection()
        if selected_index:
            selected_text = self.listbox.get(selected_index).split(": ", 1)
            category, note = selected_text[0], selected_text[1]
            if category in self.notes:
                self.notes[category].remove(note)
                if not self.notes[category]:
                    del self.notes[category]
                self.save_notes()
                self.update_listbox()
                self.current_category.set("")
                self.current_note.set("")
        else:
            messagebox.showwarning("Selection Error", "Please select a note to delete.")

    def save_notes(self):
        with open("notes.json", "w") as file:
            json.dump(self.notes, file)

    def load_notes(self):
        try:
            with open("notes.json", "r") as file:
                self.notes = json.load(file)
        except FileNotFoundError:
            self.notes = {}

    def on_select(self, event):
        selected_index = self.listbox.curselection()
        if selected_index:
            selected_text = self.listbox.get(selected_index).split(": ", 1)
            self.current_category.set(selected_text[0])
            self.current_note.set(selected_text[1])

if __name__ == "__main__":
    root = tk.Tk()
    app = NoteOrganizer(root)
    root.mainloop()
```

### Explanation:
1. **Header**: The program starts with a header containing the author name, date, and project name.
2. **Imports**: Required modules (`tkinter` for GUI and `json` for data storage) are imported.
3. **NoteOrganizer Class**: 
   - Initializes the GUI components (labels, entry fields, buttons, listbox).
   - Provides methods to add, edit, and delete notes.
   - Manages loading and saving notes to a JSON file.
   - Updates the listbox to reflect changes in notes.
4. **Main Block**: Initializes the `tkinter` root and runs the application.
5. **Comments**: Added only where necessary, focusing on code readability.
6. **Data Handling**: Uses a JSON file to store and load notes.
7. **User Interface**: Simple and intuitive, with clear labels and buttons.
8. **Error Handling**: Checks for empty inputs and selection errors with appropriate messages.
9. **File Operations**: Manages the JSON file for persistent storage of notes.