#include<iostream>
#include<iomanip>
#include<string>
using namespace std;

const int count=10;

const int MAX_TOKEN=5;

class Book{
    private:
    int id;
    string Title;
    string Author;
    bool is_borrowed;

    void Book_id(){
        static int count=1000;
        count++;
        id=count;
    }
    public:
    Book():Title(""),Author(""),is_borrowed(false),id(0){}
    Book (const string &title,const string &author):Title(title),Author(author){
        is_borrowed=false;
        Book_id();
    }
    bool borrow(){
        if(is_borrowed==false){
            is_borrowed=true;
            return true;
        }
        return false;
    }
    bool return_book(){
        if(is_borrowed==false){
            return false;
        }
        is_borrowed=false;
        return true;
    }
    int get_id()const{
        return id;
    }
    void display_info()const{
        cout<<left<<setw(10)<<get_id()<<left<<setw(10)<<get_Title()<<left<<setw(10)<<get_Author()<<left<<setw(10)<<(is_avaiable()?"TRUE":"FALSE")<<endl;
    }
        string get_Title()const{
        return Title;
    }
    string get_Author()const{
        return Author;
    }
    bool is_avaiable()const{
        if(is_borrowed){
            return false;
        }
        return true;
    }

};
class Library{
    private:
    string name;
    Book books[10];
    int count=0;
    Book* find_by_id(int id){
        for(int i=0;i<count;i++){
            if(id==books[i].get_id()){
                return &books[i];
            }
        }
        return nullptr;
    }
    bool add(const Book& book){
        int temp_id=book.get_id();
        Book* temp_book=find_by_id(temp_id);
        if(temp_book!=nullptr){
            return false;
        }
        books[count]=book;
        count++;
        return true;
    }


    public:
    Library(const string& library_name):name(library_name){}
    void add_book(const Book& book){
        if(add(book)){
            cout<<"Book added succesfully"<<endl;
        }
        else{
            cout<<"Book wasn't added "<<endl;
        }
    }
    string borrow_book_id(int id){
        Book *book=find_by_id(id);
        if(book==nullptr){
            return "THE book is not present in the library!";
        }
        if(!book->borrow()){
            cout<<"The book is already borrowed"<<endl;
        }
        else{
            return "BORROWED !";
        }
    }
    string return_book_id(int id){
        Book* book=find_by_id(id);
        if(book==nullptr){
            return "The book is not present in the library!";
        }
    }
    void list_books()const{
        cout<<left<<setw(10)<<"ID"<<left<<setw(10)<<"TITLE"<<left<<setw(10)<<"AUTHOR"<<left<<setw(10)<<"STATUS"<<endl;
        for(int i=0;i<count;++i){
            books[i].display_info();
        }
    }
    void search_by_author(const string auth_name)const{
        cout<<left<<setw(10)<<"ID"<<left<<setw(10)<<"TITLE"<<left<<setw(10)<<"AUTHOR"<<left<<setw(10)<<"STATUS"<<endl;
        for(int i=0;i<count;i++){
            if(auth_name==books[i].get_Author()){
                books[i].display_info();
            }
        }
        
    }
};

int  tokenizer(string input,string tokens[]);

int main(){
    // Book b1("C++","Nothing");
    // Book b3("C++","Nothing");
    // Book b2("c--","hush");
    // Library lib("Name");
    // lib.add_book(b1);
    // lib.add_book(b2);
    // lib.add_book(b3);
    // lib.search_by_author("Nothing");
    // lib.list_books();
    string tokens[MAX_TOKEN];
    int token=tokenizer("what are your doing here \"in this class\" ",tokens);
    cout<<"Tokens"<<token<<endl;
    for(int i=0;i<token;i++){
        cout<<tokens[i]<<endl;
    }

    return 0;
}

int tokenizer(string input,string tokens[]){
    int token=0;
    for(size_t i=0;i<input.length();i++){
        if(input[i]==' '||input[i]=='\t'||input[i]=='\r'){
            continue;
        }
        if(token>=MAX_TOKEN){
            return token;
        }
        if(input[i]=='"'){
            i++;
            while(i<input.length()&&input[i]!='"'){
                tokens[token]+=input[i];
                i++;
            }
        }
        else{
            while(i<input.length()&&input[i]!=' '){
                tokens[token]+=input[i];
                i++;
            }
        }
        token++;
    }
    return token;

}
void to_lower(string input){
    for(size_t i=0;i<input.length();i++){
        input[i]=tolower(input[i]);
    }
}

string process_cammand(Library &library){
    string input;
    string tokens[MAX_TOKEN];
    cout<<"Enter the command : "<<endl;
    cout<<" > ";
    getline(cin,input);
    int token=tokenizer(input,tokens);
    if(token>MAX_TOKEN){
        return "Invalid Input";
    }
    to_lower(tokens[0]);
    to_lower(tokens[1]);
    if(tokens[0]!="lib"||tokens[0]!="library"){
        return tokens[0]+" is not a known command";
    }
    if(token==2){
        if(tokens[1]=="list"||"-l"){
            library.list_books();
        }
        else{
            return tokens[1]+" Flag not known";
        }
    }
    else if(token==3){
        if(tokens[1]=="init"){
            library=Library(tokens[2]);
        }
        else if(tokens[1]=="-borrow"||tokens[1]!="-b"){
            int id=stoi(tokens[2]);
            return library.borrow_book_id(id);
        }
        else if(tokens[1]=="-return"||"-r"){
            int id=stoi(tokens[2]);
            return library.return_book_id(id);
        }
        else{
            return tokens[1]+" Flag not known";
        }
    }
    else if(token=4){
        if(tokens[1]=="add"||tokens[1]=="-a"){
            library.add_book()
        }
    }

}