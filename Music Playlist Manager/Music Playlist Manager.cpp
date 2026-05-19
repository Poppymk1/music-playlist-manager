#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

// ---------------- SONG CLASS ----------------
class Song {
public:
    int id;
    string title;
    string artist;

    Song() {}

    Song(int i, string t, string a) {
        id = i;
        title = t;
        artist = a;
    }
};

// ---------------- BST NODE ----------------
struct BSTNode {
    Song song;
    BSTNode* left;
    BSTNode* right;

    BSTNode(Song s) {
        song = s;
        left = NULL;
        right = NULL;
    }
};

// ---------------- PLAYLIST CLASS ----------------
class Playlist {

private:
    vector<Song> songs;

    stack<vector<Song> > undoStack;
    stack<vector<Song> > redoStack;

    stack<Song> recentSongs;

    int currentIndex;

    BSTNode* root;

public:

    Playlist() {
        currentIndex = 0;
        root = NULL;
        srand(time(0));
    }

    // ---------- SAVE STATE ----------
    void saveState() {

        undoStack.push(songs);

        while (!redoStack.empty()) {
            redoStack.pop();
        }
    }

    // ---------- BST INSERT ----------
    BSTNode* insertBST(BSTNode* node, Song s) {

        if (node == NULL) {
            return new BSTNode(s);
        }

        if (s.id < node->song.id) {
            node->left = insertBST(node->left, s);
        }
        else {
            node->right = insertBST(node->right, s);
        }

        return node;
    }

    // ---------- BUILD BST ----------
    void buildBST() {

        root = NULL;

        int i;

        for (i = 0; i < songs.size(); i++) {
            root = insertBST(root, songs[i]);
        }
    }

    // ---------- INORDER DISPLAY ----------
    void inorder(BSTNode* node) {

        if (node == NULL)
            return;

        inorder(node->left);

        cout << node->song.id << "\t"
             << node->song.title << "\t\t"
             << node->song.artist << endl;

        inorder(node->right);
    }

    // ---------- SEARCH BST ----------
    BSTNode* searchBST(BSTNode* node, int id) {

        if (node == NULL || node->song.id == id)
            return node;

        if (id < node->song.id) {
            return searchBST(node->left, id);
        }

        return searchBST(node->right, id);
    }

    // ---------- ADD SONG ----------
    void addSong() {

        saveState();

        int id;
        string title, artist;

        cout << "\nEnter Song ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Song Title: ";
        getline(cin, title);

        cout << "Enter Artist Name: ";
        getline(cin, artist);

        Song s(id, title, artist);

        songs.push_back(s);

        buildBST();

        cout << "\nSong Added Successfully!\n";
    }

    // ---------- REMOVE SONG ----------
    void removeSong() {

        if (songs.empty()) {
            cout << "\nPlaylist is Empty!\n";
            return;
        }

        saveState();

        int id;

        cout << "\nEnter Song ID to Remove: ";
        cin >> id;

        int i;

        for (i = 0; i < songs.size(); i++) {

            if (songs[i].id == id) {

                songs.erase(songs.begin() + i);

                buildBST();

                cout << "\nSong Removed Successfully!\n";
                return;
            }
        }

        cout << "\nSong Not Found!\n";
    }

    // ---------- EDIT SONG ----------
    void editSong() {

        if (songs.empty()) {
            cout << "\nPlaylist is Empty!\n";
            return;
        }

        saveState();

        int id;

        cout << "\nEnter Song ID to Edit: ";
        cin >> id;
        cin.ignore();

        int i;

        for (i = 0; i < songs.size(); i++) {

            if (songs[i].id == id) {

                cout << "Enter New Title: ";
                getline(cin, songs[i].title);

                cout << "Enter New Artist: ";
                getline(cin, songs[i].artist);

                buildBST();

                cout << "\nSong Updated Successfully!\n";
                return;
            }
        }

        cout << "\nSong Not Found!\n";
    }

    // ---------- SHOW PLAYLIST ----------
    void showPlaylist() {

        if (songs.empty()) {
            cout << "\nPlaylist is Empty!\n";
            return;
        }

        cout << "\n========== PLAYLIST ==========\n";
        cout << "ID\tTitle\t\tArtist\n";
        cout << "-----------------------------------\n";

        int i;

        for (i = 0; i < songs.size(); i++) {

            cout << songs[i].id << "\t"
                 << songs[i].title << "\t\t"
                 << songs[i].artist << endl;
        }
    }

    // ---------- RECURSIVE DISPLAY ----------
    void recursiveDisplay(int index) {

        if (index >= songs.size())
            return;

        cout << songs[index].id << "\t"
             << songs[index].title << "\t\t"
             << songs[index].artist << endl;

        recursiveDisplay(index + 1);
    }

    void showRecursively() {

        if (songs.empty()) {
            cout << "\nPlaylist is Empty!\n";
            return;
        }

        cout << "\n===== RECURSIVE PLAYLIST =====\n";
        cout << "ID\tTitle\t\tArtist\n";
        cout << "-----------------------------------\n";

        recursiveDisplay(0);
    }

    // ---------- NEXT SONG ----------
    void nextSong() {

        if (songs.empty()) {
            cout << "\nPlaylist is Empty!\n";
            return;
        }

        recentSongs.push(songs[currentIndex]);

        currentIndex = (currentIndex + 1) % songs.size();

        cout << "\nNow Playing: "
             << songs[currentIndex].title
             << " by "
             << songs[currentIndex].artist
             << endl;
    }

    // ---------- PREVIOUS SONG ----------
    void previousSong() {

        if (songs.empty()) {
            cout << "\nPlaylist is Empty!\n";
            return;
        }

        recentSongs.push(songs[currentIndex]);

        currentIndex =
            (currentIndex - 1 + songs.size()) % songs.size();

        cout << "\nNow Playing: "
             << songs[currentIndex].title
             << " by "
             << songs[currentIndex].artist
             << endl;
    }

    // ---------- REPLAY SONG ----------
    void replaySong() {

        if (recentSongs.empty()) {
            cout << "\nNo Song to Replay!\n";
            return;
        }

        Song s = recentSongs.top();

        cout << "\nReplaying: "
             << s.title
             << " by "
             << s.artist
             << endl;
    }

    // ---------- UNDO ----------
    void undo() {

        if (undoStack.empty()) {
            cout << "\nNothing to Undo!\n";
            return;
        }

        redoStack.push(songs);

        songs = undoStack.top();
        undoStack.pop();

        buildBST();

        cout << "\nUndo Successful!\n";
    }

    // ---------- REDO ----------
    void redo() {

        if (redoStack.empty()) {
            cout << "\nNothing to Redo!\n";
            return;
        }

        undoStack.push(songs);

        songs = redoStack.top();
        redoStack.pop();

        buildBST();

        cout << "\nRedo Successful!\n";
    }

    // ---------- SHUFFLE ----------
    void shufflePlaylist() {

        if (songs.empty()) {
            cout << "\nPlaylist is Empty!\n";
            return;
        }

        saveState();

        random_shuffle(songs.begin(), songs.end());

        cout << "\nPlaylist Shuffled Successfully!\n";
    }

    // ---------- SEARCH SONG ----------
    void searchByID() {

        if (songs.empty()) {
            cout << "\nPlaylist is Empty!\n";
            return;
        }

        int id;

        cout << "\nEnter Song ID to Search: ";
        cin >> id;

        BSTNode* result = searchBST(root, id);

        if (result == NULL) {

            cout << "\nSong Not Found!\n";
        }
        else {

            cout << "\nSong Found!\n";

            cout << "ID: " << result->song.id << endl;
            cout << "Title: " << result->song.title << endl;
            cout << "Artist: " << result->song.artist << endl;
        }
    }

    // ---------- BST SORTED ----------
    void showBSTSorted() {

        if (songs.empty()) {
            cout << "\nPlaylist is Empty!\n";
            return;
        }

        cout << "\n===== BST SORTED PLAYLIST =====\n";
        cout << "ID\tTitle\t\tArtist\n";
        cout << "-----------------------------------\n";

        inorder(root);
    }
};

// ---------------- MAIN FUNCTION ----------------
int main() {

    Playlist p;

    int choice;

    do {

        cout << "\n\n========== MUSIC PLAYLIST MANAGER ==========\n";

        cout << "1. Add Song\n";
        cout << "2. Remove Song\n";
        cout << "3. Edit Song\n";
        cout << "4. Show Playlist\n";
        cout << "5. Show Playlist Recursively\n";
        cout << "6. Next Song\n";
        cout << "7. Previous Song\n";
        cout << "8. Replay Song\n";
        cout << "9. Undo\n";
        cout << "10. Redo\n";
        cout << "11. Shuffle Playlist\n";
        cout << "12. Search Song by ID (BST)\n";
        cout << "13. Show BST Sorted Playlist\n";
        cout << "0. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice) {

        case 1:
            p.addSong();
            break;

        case 2:
            p.removeSong();
            break;

        case 3:
            p.editSong();
            break;

        case 4:
            p.showPlaylist();
            break;

        case 5:
            p.showRecursively();
            break;

        case 6:
            p.nextSong();
            break;

        case 7:
            p.previousSong();
            break;

        case 8:
            p.replaySong();
            break;

        case 9:
            p.undo();
            break;

        case 10:
            p.redo();
            break;

        case 11:
            p.shufflePlaylist();
            break;

        case 12:
            p.searchByID();
            break;

        case 13:
            p.showBSTSorted();
            break;

        case 0:
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while(choice != 0);

    return 0;
}
