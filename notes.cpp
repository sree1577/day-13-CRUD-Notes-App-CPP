#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Note {
public:
    int id;
    string title;
    string content;
};

vector<Note> notes;
int nextId = 1;
const string FILE_NAME = "notes.txt";

// Load notes from file
void loadNotes() {
    ifstream file(FILE_NAME);
    if (!file) return;

    Note n;
    while (file >> n.id) {
        file.ignore();
        getline(file, n.title);
        getline(file, n.content);
        notes.push_back(n);
        nextId = max(nextId, n.id + 1);
    }
    file.close();
}

// Save notes to file
void saveNotes() {
    ofstream file(FILE_NAME);
    for (auto &n : notes) {
        file << n.id << "\n"
             << n.title << "\n"
             << n.content << "\n";
    }
    file.close();
}

// Create note
void createNote() {
    Note n;
    n.id = nextId++;

    cin.ignore();
    cout << "Enter title: ";
    getline(cin, n.title);

    cout << "Enter content: ";
    getline(cin, n.content);

    notes.push_back(n);
    saveNotes();

    cout << " Note created successfully!\n";
}

// Read notes
void readNotes() {
    if (notes.empty()) {
        cout << " No notes available.\n";
        return;
    }

    for (auto &n : notes) {
        cout << "\nID: " << n.id
             << "\nTitle: " << n.title
             << "\nContent: " << n.content
             << "\n-----------------------";
    }
}

// Update note
void updateNote() {
    int id;
    cout << "Enter note ID to update: ";
    cin >> id;

    for (auto &n : notes) {
        if (n.id == id) {
            cin.ignore();
            cout << "Enter new title: ";
            getline(cin, n.title);

            cout << "Enter new content: ";
            getline(cin, n.content);

            saveNotes();
            cout << " Note updated successfully!\n";
            return;
        }
    }

    cout << " Note not found.\n";
}

// Delete note
void deleteNote() {
    int id;
    cout << "Enter note ID to delete: ";
    cin >> id;

    for (auto it = notes.begin(); it != notes.end(); ++it) {
        if (it->id == id) {
            notes.erase(it);
            saveNotes();
            cout << "🗑️ Note deleted successfully!\n";
            return;
        }
    }

    cout << " Note not found.\n";
}

int main() {
    loadNotes();
    int choice;

    do {
        cout << "\n CRUD Notes Application\n";
        cout << "1. Create Note\n";
        cout << "2. Read Notes\n";
        cout << "3. Update Note\n";
        cout << "4. Delete Note\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: createNote(); break;
        case 2: readNotes(); break;
        case 3: updateNote(); break;
        case 4: deleteNote(); break;
        case 0: cout << "👋 Exiting...\n"; break;
        default: cout << "⚠️ Invalid choice\n";
        }
    } while (choice != 0);

    return 0;
}
