#include <iostream>
#include <fstream>
#include <unordered_map>
#include <queue>
#include <vector>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    Node(Node* l, Node* r) : ch(0), freq(l->freq+r->freq), left(l), right(r) {}
};

struct Compare {
    bool operator()(Node* a, Node* b) { return a->freq > b->freq; }
};

// Generate Huffman codes
void buildCodes(Node* node, string str, unordered_map<char,string>& codes) {
    if(!node) return;
    if(!node->left && !node->right) {
        codes[node->ch] = str;
        return;
    }
    buildCodes(node->left, str+"0", codes);
    buildCodes(node->right, str+"1", codes);
}

int main(int argc, char* argv[]){
    if(argc != 2){ cout<<"Usage: ./compressor.exe <input.txt>\n"; return 1; }

    string inputFile = argv[1];
    ifstream fin(inputFile, ios::binary);
    if(!fin){ cout<<"Error opening input file\n"; return 2; }

    // Count frequency
    unordered_map<char,int> freq;
    char c;
    while(fin.get(c)) freq[c]++;
    fin.clear(); fin.seekg(0);

    // Build Huffman tree
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for(auto &p: freq) pq.push(new Node(p.first,p.second));
    while(pq.size()>1){
        Node* l = pq.top(); pq.pop();
        Node* r = pq.top(); pq.pop();
        pq.push(new Node(l,r));
    }
    Node* root = pq.top();

    // Build codes
    unordered_map<char,string> codes;
    buildCodes(root, "", codes);

    // Open output file
    string outputFile = inputFile.substr(0,inputFile.find_last_of(".")) + "-compressed.bin";
    ofstream fout(outputFile, ios::binary);
    if(!fout){ cout<<"Error creating output file\n"; return 3; }

    // Write table: number of entries
    unsigned short n = codes.size();
    fout.write((char*)&n,sizeof(n));
    for(auto &p: codes){
        fout.put(p.first);
        unsigned char len = p.second.size();
        fout.put(len);

        unsigned char byte = 0, count = 0;
        for(char b: p.second){
            byte <<=1;
            if(b=='1') byte|=1;
            count++;
            if(count==8){ fout.put(byte); byte=0; count=0; }
        }
        if(count>0){ byte <<= (8-count); fout.put(byte); }
    }

    // Encode file
    unsigned char buffer=0, count=0;
    while(fin.get(c)){
        string code = codes[c];
        for(char b: code){
            buffer <<=1;
            if(b=='1') buffer|=1;
            count++;
            if(count==8){ fout.put(buffer); buffer=0; count=0; }
        }
    }
    // Write remaining bits
    unsigned char padding = (count==0)?0:(8-count);
    if(count>0) { buffer <<= (8-count); fout.put(buffer); }
    fout.put(padding); // store padding in last byte

    fin.close();
    fout.close();
    cout<<"Compressed File: "<<outputFile<<"\n";
    return 0;
}
