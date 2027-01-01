#include<iostream>
#include<iomanip>
#include<string>
using namespace std;

constexpr int MAX_TOKEN=5;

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
    Book() : id(0),is_borrowed(false){}
    Book (const string& title,const string& author):id(0),Title(title),Author(author),is_borrowed(false){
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
        cout<<left<<setw(10)<<get_id()<<left<<setw(10)<<get_Title()<<left<<setw(10)<<get_Author()<<left<<setw(10)<<(is_available()?"TRUE":"FALSE")<<endl;
    }
        string get_Title()const{
        return Title;
    }
    string get_Author()const{
        return Author;
    }
    bool is_available()const{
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
    Library()=default;
    Library(const string& library_name):name(library_name){}
    string add_book(const string& book_title,const string &auth_name){
        Book book(book_title,auth_name);
        if(add(book)){
            return"Book added successfully";
        }
        return "Book wasn't added ";
    }
    string borrow_book_id(int id){
        Book *book=find_by_id(id);
        if(book==nullptr){
            return "THE book is not present in the library!";
        }
        if(!book->borrow()){
            return"The book is already borrowed";
        }
        return "BORROWED !";
    }
    string return_book_id(int id){
        Book* book=find_by_id(id);
        if(book==nullptr){
            return "The book is not present in the library!";
        }
        if(book->return_book()){
            return to_string(id)+" The book is returned";
        }
        return to_string(id)+" The book was never issued";
    }
    void list_books()const{
        cout<<left<<setw(10)<<"ID"<<left<<setw(10)<<"TITLE"<<left<<setw(10)<<"AUTHOR"<<left<<setw(10)<<"STATUS"<<endl;
        for(int i=0;i<count;++i){
            books[i].display_info();
        }
    }
    void search_by_author(const string &auth_name)const{
        cout<<left<<setw(10)<<"ID"<<left<<setw(10)<<"TITLE"<<left<<setw(10)<<"AUTHOR"<<left<<setw(10)<<"STATUS"<<endl;
        for(int i=0;i<count;i++){
            if(auth_name==books[i].get_Author()){
                books[i].display_info();
            }
        }
        
    }
};


int  tokenizer(const string &input,string tokens[]);
int process_command(Library &library,string& message);
int main(){
    Library lib;
    string message;
    int r_val=-1;
    while(r_val!=0){
        r_val=process_command(lib,message);
        cout<<message<<endl;
    }

    return 0;
}

int tokenizer(const string &input,string tokens[]){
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
void to_lower(string& input){
    for(size_t i=0;i<input.length();i++){
        input[i]=static_cast<char>(tolower(static_cast<unsigned char>(input[i])));
    }
}

int process_command(Library &library,string &message){
    string input;
    string tokens[MAX_TOKEN];
    cout<<"Enter the command : "<<endl;
    cout<<" > ";
    getline(cin,input);
    int token=tokenizer(input,tokens);
    if(token>MAX_TOKEN){
        message= "Invalid Input";
        return -1;
    }
    to_lower(tokens[0]);
    to_lower(tokens[1]);
    if(tokens[0]!="lib"&&tokens[0]!="library"){
        message= tokens[0]+" is not a known command";
        return -1;
    }
    if(tokens[1]=="quit"){
        message="Quiting!";
        return 0;
    }
    if(token==2){
        if(tokens[1]=="list"){
            library.list_books();
            message="Listing all the books";
            return 1;
        }
        message=tokens[1]+" Flag not known";
        return -1;
    }
    else if(token==3){
        if(tokens[1]=="init"){
            library=Library(tokens[2]);
            message="Library "+tokens[2]+" created! ";
            return 1;
        }
        else if(tokens[1]=="borrow"){
            int id=stoi(tokens[2]);
            message=library.borrow_book_id(id);
            return 1;
        }
        else if(tokens[1]=="return"){
            int id=stoi(tokens[2]);
            message=library.return_book_id(id);
            return 1;
        }
        message=tokens[1]+" Flag not known";
        return -1;

    }
    else if(token==4){
        if(tokens[1]=="add"){
            message=library.add_book(tokens[2],tokens[3]);
            return 1;
        }
        else if((tokens[1]=="list")&&(tokens[2]=="-author"||tokens[2]=="-a")){
            library.search_by_author(tokens[3]);
            message=" ";
            return 1;
        }
        message=tokens[1]+" Flag not known";
        return -1;
    }
    message="Wrong input!";
    return -1;

}