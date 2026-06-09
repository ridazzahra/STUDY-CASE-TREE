#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Node{
    string name;
    Node* parent;
    vector<Node*> child;

    Node(string n, Node* p = nullptr) : name(n), parent(p) {}
};

class FolderSystem{
private:
    Node* root;

    Node* findRecursive (Node* curr, string target){
        if(curr->name == target) return curr;
        for(Node* child : curr->child){
            Node* result = findRecursive (child, target);
            if(result != nullptr) return result;
        }
        return nullptr;
    }

    void deleteSubtree (Node* node){
        for (Node* child : node->child){
            deleteSubtree(child);
        }
        delete node;
    }

public:
    FolderSystem(string rootName){
        root = new Node(rootName);
    }

    Node* getRoot() { return root; }

    void addFolder (string parentName, string newName){
        Node* parent = findRecursive(root, parentName);
        if(parent){
            parent->child.push_back(new Node(newName, parent));
            cout << "Folder '" << newName << "' berhasil dibuat di dalam '" << parentName << "'.\n";
        }else{
            cout << "Error: Folder induk '" << parentName << "' tidak ditemukan.\n";
        }
    }

    void deleteFolder(string folderName){
        if(folderName == root->name){
            cout << "Error: Tidak dapat menghapus root directory.\n";
            return;
        }

        Node* target = findRecursive(root, folderName);
        if(target){
            Node* parent = target->parent;
            auto& siblings = parent->child;
            siblings.erase(remove(siblings.begin(), siblings.end(), target), siblings.end());
            deleteSubtree(target);
            cout << "Folder '" << folderName << "' beserta isinya telah dihapus.\n";
        }else{
            cout << "Error: Folder '" << folderName << "' tidak ditemukan.\n";
        }
    }

    void hierarki(Node* node, int depth = 0){
        for(int i = 0; i < depth; i++) cout << " ";
        if(depth > 0) cout << "|-- ";
        cout << node->name << endl;

        for(Node* children : node->child){
            hierarki(children, depth+1);
        }
    }

    void searchFolder(string name){
        Node* result = findRecursive(root, name);
        if(result){
            cout << "Folder '" << name << "' ditemukan.\n";
        }else{
            cout << "Folder '" << name << "' tidak ditemukan.\n";
        }
    }

    int countFolder(Node* node){
        int count = 1;
        for(Node* children : node->child){
            count += countFolder(children);
        }
        return count;
    }

    string fullPath(string name){
        Node* node = findRecursive(root, name);
        if(!node) return "Folder tidak ditemukan.";

        string path = "";
        Node* curr = node;
        while(curr != nullptr){
            path = curr->name + (path == "" ? "" : "/" + path);
            curr = curr->parent;
        }
        return path;
    }

    void preorder(Node* node){
        if(!node) return;
        cout << node->name << " ";
        for(Node* children : node->child){
            preorder(children);
        }
    }

    void postorder(Node* node){
        if(!node) return;
        for(Node* children : node->child){
            postorder(children);
        }
        cout << node->name << " ";
    }
};

int main(){
    FolderSystem fs("C:");

    fs.addFolder("C:", "Users");
    fs.addFolder("C:", "Program Files");
    fs.addFolder("Users", "Admin");
    fs.addFolder("Admin", "Documents");
    fs.addFolder("Admin", "Pictures");
    fs.addFolder("Program Files", "Yey");

    cout << "\n--- Struktur Direktori Awal ---\n";
    fs.hierarki(fs.getRoot());

    cout << "\n--- Informasi Sistem ---\n";
    cout << "Total Folder: " << fs.countFolder(fs.getRoot()) << endl;
    cout << "Path Lengkap 'Pictures': " << fs.fullPath("Pictures") << endl;

    cout << "\n--- Traversal ---\n";
    cout << "Preorder: "; fs.preorder(fs.getRoot()); cout << endl;
    cout << "Postorder: "; fs.postorder(fs.getRoot()); cout << endl; 

    cout << "\n--- Mencari Folder ---\n";
    fs.searchFolder("Admin");
    fs.searchFolder("Games");

    cout << "\n--- Menghapus Folder 'Users' ---\n";
    fs.deleteFolder("Users");

    cout << "\n--- Struktur Direktori Akhir ---\n";
    fs.hierarki(fs.getRoot());
    cout << "Total Folder Sekarang: " << fs.countFolder(fs.getRoot()) << endl;

    return 0;

}