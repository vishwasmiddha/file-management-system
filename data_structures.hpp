#ifndef DATA_STRUCTURES_HPP
#define DATA_STRUCTURES_HPP
#include <iostream>
#include <ctime>
#include <vector>
using namespace std;

// Linked List Node for chaining in hashmap
template <typename T1, typename T2>
class map_node{
    public:
    // Attributes
    T1 key;
    T2 value;
    map_node* prev;
    map_node* next;
    // Constructor without previous node provided
    map_node(T1 input_key, T2 input_value){
        key = input_key;
        value = input_value;
        prev = nullptr;
        next = nullptr;
    }
    // Constructor with previous node provided
    map_node(T1 input_key, T2 input_value, map_node* node){
        key = input_key;
        value = input_value;
        prev = node;
        next = nullptr;
    }
};

// Hashmap implementation with chaining
template <typename T1, typename T2>
class hashmap{
    // Attributes
    vector<map_node<T1, T2>*> hashmap_vector;
    int buckets;
    public:
    // Constructor with input as number of buckets
    hashmap(int k=10000){
        buckets = k;
        hashmap_vector.assign(k,nullptr);
    }
    // Destructor
    ~hashmap();
    // Push and get methods
    void push(T1 key, T2 value); // If key does not exist, push the key-value pair, else update the value
    pair<T2,bool> get(T1 key); // Bool returns whether the provided key exists in the hashmap
};

// TreeNode class holds the data for every file version
class TreeNode{
    // Attributes
    int version_id;
    string content;
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp; 
    TreeNode* parent;
    vector<TreeNode*> children;
    public:
    // Constructor function called when a new branch is created
    TreeNode(string content, int version_id, TreeNode* par);
    // Constructor function called when a new file is created and a root node is to be created
    TreeNode(string filename);
    // Destructor
    ~TreeNode();
    // Getter functions
    void printcontent();
    bool is_snapshotted();
    string getContent();
    TreeNode* getParent() {return parent;}
    time_t getSnapshotTime() {return (snapshot_timestamp);}
    string getMessage(){return message;}
    int getVersionID() {return version_id;}
    int getCreatedTime() {return created_timestamp;}
    vector<TreeNode*>* getChildren(){return &children;}
    // Setter functions
    void update_content(string content);
    void snapshot(string message);
};

// Tree stores the data for every file with unique filename
class Tree{
    // Attributes
    TreeNode* root;
    int total_versions;
    TreeNode* active_version;
    hashmap<int,TreeNode*>* version_map;
    public:
    // Constructor 
    Tree(string fname);
    // Destructor
    ~Tree();
    // Getter functions
    int getTotalVersions() {return total_versions;}
    TreeNode* getRoot() {return root;}
    TreeNode* getActiveVersion() {return active_version;}
    hashmap<int,TreeNode*>* getVersionMap() {return version_map;}
    // Setter functions
    void setTotalVersions(int input) {total_versions = input;}
    void setRoot(TreeNode* root_node) {root = root_node;}
    void setActiveVersion(TreeNode* version) {active_version = version;}
    void setVersionMap(hashmap<int,TreeNode*>* map) {version_map = map;}
};

// Max Heap to get Biggest trees and recent files
template <typename T>
class MaxHeap{
    // Attributes
    vector<pair<T,string>> v;
    hashmap<string,int> map_files;
    // Heap functions
    int Heap_down(int i,vector<pair<T,string>> &v2, bool recent);
    int Heap_up(int i);
    // Default destructor will suffice
    public:
    // Constructor
    MaxHeap(int buckets=10000) : v(), map_files(buckets), size(0) {}
    // Methods
    void push(pair<T,string> p);
    string front();
    pair<T,string> pop(vector<pair<T,string>> &v2, bool recent);
    vector<pair<T,string>> top_n(int n, bool recent);       // Method return top n maximum entries
    void goTop(string filename, time_t time);      // Method swaps node with parent till it becomes root
    void increment(string filename);       // Method increments the value(number of versions) of the provided filename
    int size=0; // Attribute with number of elements
};

// Commands
bool create(string filename,hashmap<string,Tree*> &filemap, MaxHeap<pair<time_t,int>> &modify_heap, MaxHeap<int> &size_heap);
bool read(string filename,hashmap<string,Tree*> &filemap);
bool update(string filename, string content, hashmap<string,Tree*> &filemap, MaxHeap<pair<time_t,int>> &modify_heap, MaxHeap<int> &size_heap);
bool insert(string filename, string content,hashmap<string,Tree*> &filemap, MaxHeap<pair<time_t,int>> &modify_heap, MaxHeap<int> &size_heap);
bool snapshot(string filename, string message, hashmap<string,Tree*> &filemap);
bool rollback(string filename, int version_id, hashmap<string,Tree*> &filemap);
bool history(string filename, hashmap<string,Tree*> &filemap);
void recent_files(int num,MaxHeap<pair<time_t,int>> &heap);
void biggest_trees(int num,MaxHeap<int> &heap);

// Helper function definitions
bool valid_int(string s);
int hash_function(int input, int buckets);
int hash_function(string input, int buckets);
pair<string,bool> extract_text(string &content);

#endif