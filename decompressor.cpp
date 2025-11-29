#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
using namespace std;

string byteToBin(unsigned char b){
    string s="";
    for(int i=7;i>=0;i--) s += (b>>i &1)?'1':'0';
    return s;
}

int main(int argc, char* argv[]){
    if(argc != 2){ cout<<"Usage: ./decompressor.exe <compressed file>\n"; return 1; }

    string inputFile = argv[1];
    ifstream fin(inputFile, ios::binary);
    if(!fin){ cout<<"Error opening input file\n"; return 2; }

    string outputFile = inputFile.substr(0,inputFile.find("-compressed")) + "-decompressed.txt";
    ofstream fout(outputFile, ios::binary);
    if(!fout){ cout<<"Error creating output file\n"; return 3; }

    // Read Huffman table
    unsigned short n;
    fin.read((char*)&n,sizeof(n));
    unordered_map<string,char> decodeMap;
    for(int i=0;i<n;i++){
        char ch; fin.get(ch);
        unsigned char len; fin.get((char&)len);
        string code="";
        unsigned char byte; int readBits=0;
        while(code.size()<len){
            fin.get((char&)byte);
            string b = byteToBin(byte);
            for(char bit:b){
                if(code.size()<len) code += bit;
            }
        }
        decodeMap[code]=ch;
    }

    // Read remaining data into binary string
    string binData="";
    vector<unsigned char> bytes;
    unsigned char byte;
    while(fin.get((char&)byte)) bytes.push_back(byte);

    if(bytes.empty()){ cout<<"No data to decompress\n"; return 4; }

    // Last byte is padding
    unsigned char padding = bytes.back();
    bytes.pop_back();

    for(unsigned char b: bytes) binData += byteToBin(b);
    if(padding>0) binData = binData.substr(0, binData.size()-padding);

    // Decode
    size_t pos=0;
    while(pos<binData.size()){
        string cur="";
        bool found=false;
        for(size_t len=1; len<=binData.size()-pos; len++){
            cur = binData.substr(pos,len);
            if(decodeMap.find(cur)!=decodeMap.end()){
                fout.put(decodeMap[cur]);
                pos += len;
                found=true;
                break;
            }
        }
        if(!found) break;
    }

    fin.close();
    fout.close();
    cout<<"Decompressed File: "<<outputFile<<"\n";
    return 0;
}
