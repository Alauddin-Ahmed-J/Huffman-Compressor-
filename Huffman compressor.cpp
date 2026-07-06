#include<iostream>
#include<cstdlib>
#include<iomanip>
#include<fstream>
#include<vector>
#include<string>
#include<queue>
#include<map>
using namespace std;
class Node{
public:
char ch;
int frequency;
Node* right;
Node* left;
Node(char c,int f){
ch = c;
frequency = f;
right = nullptr;
left = nullptr;
}
};
class comparison{
public:
bool operator()(Node* a, Node* b){
return a -> frequency > b -> frequency;
}
};
class potato{
private:
string text;
string decodedtext;
map<char,int> frequency;
map<char,string>codes;
vector <Node*> nodes;
priority_queue<
Node*,
vector<Node*>,
comparison
> pq;
Node* root = nullptr;
vector<unsigned char> packeddata;
int validbits = 0;
string encodedtext;
string unpackedtext;
public:
bool input(string filename){
ifstream file(filename , ios::binary);
if(!file){
cout << "File not found " << endl;
return false;
}
text.clear();
char ch;
while(file.get(ch)){
text += ch;
}
file.close();
return true;
}
void count(){
for(char c : text){
frequency[c]++;
}
}
void inputtext(){
cout << "Enter text: " << endl;
getline (cin,text);
}
void conversion(){
for(auto &pair : frequency){
Node* newNode = new Node(pair.first,pair.second);
nodes.push_back(newNode);
}
}
void pqload(){
for(Node* node : nodes){
pq.push(node);
}
}
void tree(){
while(pq.size() > 1){
Node* left = pq.top();
pq.pop();
Node* right = pq.top();
pq.pop();
Node* parent = new Node(
'*',
left -> frequency + right -> frequency
);
parent -> left = left;
parent -> right = right;
pq.push(parent);
}
if(pq.empty()){
cout << "error " << endl;
exit(1);
}
root = pq.top();
}
void generate(){
codegenerator(root , "");
}
void codegenerator(Node* current, string code){
if(current == nullptr){
return;
}
if(current -> left == nullptr &&
current -> right == nullptr){
if(code.empty()){
code = "0";
}
codes[current -> ch] = code;
return;
}
codegenerator(current -> left,code + "0");
codegenerator(current -> right,code + "1");
}
void encode(){
for(char c : text){
encodedtext += codes[c];
}
validbits = encodedtext.length();
}
void deleteTree(Node* node){
    if(node == nullptr){
        return;
    }
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}
void displaycode(){
for(auto &pair : codes){
cout << pair.first
<< " -> " 
<< pair.second
<< endl;
}
}
void displayencoded(){
cout << "encoded: " << encodedtext << endl;
}
void decode(string bits){
decodedtext.clear();
if(root -> left == nullptr &&
root -> right == nullptr){
for(char bit : bits){
decodedtext += root -> ch;
}
return;
}
Node* current = root;
for( char bit : bits){
if(bit == '0'){
current = current -> left;
}
else{
current = current -> right;
}
if(current -> left == nullptr &&
current -> right == nullptr){
decodedtext += current -> ch;
current = root;
}
}
}
void decodeddisplay(){
cout << "decoded: " << decodedtext << endl;
}
void compressed(string filename){
    double originalbytes;
    if(filename == ""){
        originalbytes = text.size();
    }
    else{
        ifstream original(filename, ios::binary | ios::ate);
        originalbytes = original.tellg();
        original.close();
    }
    ifstream compressed("compressed.bin", ios::binary | ios::ate);
    double compressedbytes = compressed.tellg();
    compressed.close();
    cout << fixed << setprecision(2);
    cout << "Original size: ";
    if(originalbytes < 1024)
        cout << originalbytes << " B";
    else if(originalbytes < 1024 * 1024)
        cout << originalbytes / 1024 << " KB";
    else if(originalbytes < 1024 * 1024 * 1024)
        cout << originalbytes / (1024 * 1024) << " MB";
    else
        cout << originalbytes / (1024 * 1024 * 1024) << " GB";
    cout << endl;
    cout << "Compressed size: ";
    if(compressedbytes < 1024)
        cout << compressedbytes << " B";
    else if(compressedbytes < 1024 * 1024)
        cout << compressedbytes / 1024 << " KB";
    else if(compressedbytes < 1024 * 1024 * 1024)
        cout << compressedbytes / (1024 * 1024) << " MB";
    else
        cout << compressedbytes / (1024 * 1024 * 1024) << " GB";
    cout << endl;
    double saved = originalbytes - compressedbytes;
    cout << "Saved: ";
    if(saved < 1024)
        cout << saved << " B";
    else if(saved < 1024 * 1024)
        cout << saved / 1024 << " KB";
    else if(saved < 1024 * 1024 * 1024)
        cout << saved / (1024 * 1024) << " MB";
    else
        cout << saved / (1024 * 1024 * 1024) << " GB";
    cout << endl;
    cout << "Reduction: "
         << (saved / originalbytes) * 100
         << "%" << endl;
}
void bitpack(){
unsigned char currentbyte = 0;
int bitcount = 0;
for(char bit : encodedtext){
if(bit == '1'){
currentbyte |= (1 << (7 - bitcount));
}
bitcount++;
if(bitcount == 8){
packeddata.push_back(currentbyte);
currentbyte = 0;
bitcount = 0;
}
}
if(bitcount > 0){
packeddata.push_back(currentbyte);
}
}
void displaybits(){
cout << "Packed Bytes: ";
for(unsigned char byte :packeddata){
cout << (int)byte << " ";
}
cout << endl;
}
void bitunpack(){
unpackedtext.clear();
for(unsigned char byte : packeddata){
 for(int i = 7; i >= 0; i--){
 int bit = (byte >> i) & 1;
  unpackedtext += (bit ? '1' : '0');
  if(unpackedtext.length() == validbits){
  return;
  }
 }
}
}
void displayunpacked(){
    cout << "Unpacked: " << unpackedtext << endl;
}
void savecompressed(){
    ofstream file("compressed.bin", ios::binary);
    if(!file){
        cout << "Error (file didnt want to live in the same world as you)" << endl;
        return;
    }
    file.write((char*)&validbits, sizeof(validbits));
    int tablesize = codes.size();
    file.write((char*)&tablesize, sizeof(tablesize));
    for(auto &pair : codes){
        file.write((char*)&pair.first, sizeof(char));
        int length = pair.second.length();
        file.write((char*)&length, sizeof(length));
        file.write(pair.second.c_str(), length);
    }
    int size = packeddata.size();
    file.write((char*)&size, sizeof(size));
    file.write((char*)packeddata.data(), size);
    file.close();
}
void sd(){
cout << "File saved successfully " << endl;
}
void loadtable(){
ifstream file ("compressed.bin",ios :: binary);
file.read((char*)& validbits,sizeof(validbits));
int tablesize;
file.read((char*)&tablesize,sizeof(tablesize));
codes.clear();
for(int i = 0; i < tablesize; i++){
char ch;
int length;
file.read((char*)&ch,sizeof(ch));
file.read((char*)&length,sizeof(length));
string code(length , ' ');
file.read (&code[0],length);
codes[ch] = code;
}
int size;
file.read((char*)&size,sizeof(size));
packeddata.resize(size);
file.read((char*)packeddata.data(),size);
file.close();
}
void rebuildtree(){
deleteTree(root);
root = new Node('*' , 0);
for(auto &pair : codes){
char ch = pair.first;
string code = pair.second;
Node* current = root;
for(char bit : code){
if(bit == '0'){
if(current -> left == nullptr){
current -> left = new Node('*',0);
}
current = current -> left;
}
else{
if(current -> right == nullptr){
current -> right = new Node('*',0);
}
current = current -> right;
}
}
current ->ch = ch;
}
}
string getencoded(){
return encodedtext;
}
string getunpacked(){
return unpackedtext;
}
~potato(){
deleteTree(root);
}
};
int main()
{
while(true){
string filename;
potato p;
potato p2;
int pick;
cout << "==MENU== " << endl;
cout << "1. Compress Text " << endl;
cout << "2. Compress File " << endl;
cout << "3. Exit " << endl;
cout << "Enter choice: ";
cin >> pick;
cin.ignore();
if(pick == 3){
break;
}
if(pick == 1){
filename = "";
p.inputtext();
}
else if (pick == 2){
cout << "enter File path: " << endl;
getline(cin,filename);
if(!p.input(filename)){
continue;
}
}
else{
cout << "Wrong choice " << endl;
continue;
}
    p.count();
    p.conversion();
    p.pqload();
    p.tree();
    p.generate();
    p.encode();
    p.decode(p.getencoded());
    p.bitpack();
    p.bitunpack();
    p.savecompressed();
    p.compressed(filename);
p2.loadtable();
p2.rebuildtree();
p2.bitunpack();
p2.decode(p2.getunpacked());
p2.sd();
int choice;
do{
cout << "\n========== MENU ==========" << endl;
cout << "would you like some details \n" << endl;
        cout << "1. Display Huffman Codes" << endl;
        cout << "2. Display Encoded Text" << endl;
        cout << "3. Display Packed Bytes" << endl;
        cout << "4. Display Decoded Text" << endl;
        cout << "5. return to compression menu " << endl;
        cout << "6. Exit" << endl;
        cout << "enter choice" << endl;
        cin >> choice;
        switch(choice){
        case 1:
        p.displaycode();
        break;
        case 2:
        p.displayencoded();
        break;
        case 3:
        p.displaybits();
        break;
        case 4: 
        p2.decodeddisplay();
        break;
        case 5:
        break;
        case 6:
        cout << "Bye " << endl;
        return 0;
        break;
        default:
        cout << "invalid choice " << endl;
        }
}while (choice != 5);
}
}