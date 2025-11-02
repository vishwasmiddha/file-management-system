#include "data_structures.hpp"
#include <iostream>
using namespace std;

int mapsize = 1000;

// This constructor is called to construct a non-root node whenever an attempt to edit a snapshotted node is made.
TreeNode::TreeNode(string cont, int versionid, TreeNode* par){
    content = cont;
    snapshot_timestamp = 0;
    version_id = versionid;
    created_timestamp = time(nullptr);
    parent = par;
    children.assign({});
    par->children.push_back(this);
}

// This constructor is called to construct a root node whenever a new file is created.
TreeNode::TreeNode(string filename){
    content = "";
    message = "File " + filename + " was created.";
    created_timestamp = time(nullptr);
    snapshot_timestamp = created_timestamp;
    version_id = 0;
    parent = nullptr;
    children.assign({});
}

// Getter function to print the file version's content.
void TreeNode::printcontent(){
    cout << content << "\n";
}

// Getter function to check if the current file version is snapshotted
bool TreeNode::is_snapshotted(){
    return (snapshot_timestamp!=0);
}

// Setter function to update the content of the current file version
void TreeNode::update_content(string content){
    this->content = content;
}

// Getter function
string TreeNode::getContent(){
    return content;
}

// Setter function to snapshot the current file version
void TreeNode::snapshot(string msg){
    message = msg;
    snapshot_timestamp = time(nullptr);
}

// Constructor function to create file
Tree::Tree(string fname){
    root = new TreeNode(fname);
    active_version = root;
    hashmap<int,TreeNode*> m(mapsize);
    version_map= new hashmap<int,TreeNode*>(mapsize);
    total_versions = 1;
}

// Destructor for a file
Tree::~Tree(){
    delete root;
    root = nullptr;
    delete version_map;
    version_map = nullptr;
    active_version = nullptr;
}

// Destructor for tree node
TreeNode::~TreeNode() {
    // delete all children recursively
    for (TreeNode* child : children) {
        delete child;
    }
}
