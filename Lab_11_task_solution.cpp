#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>    /// Lab 11 task solution for random data, the data given by sir was loading and didnot genearate output in 40 minutes
#include <ctime>
using namespace std;

struct Student {
    int id;
    string name;
    string dept;
    int semester;
    double cgpa;
    int credits;
    int year;
};

struct Node {
    Student data;
    Node* next;
};


Node* createNode(Student s) {
    Node* n = new Node;
    n->data = s;
    n->next = nullptr;
    return n;
}

void append(Node*& head, Student s) {
    Node* n = createNode(s);
    if (!head) {
        head = n;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = n;
}

Node* copyList(Node* head) {
    Node* newHead = nullptr;
    while (head) {
        append(newHead, head->data);
        head = head->next;
    }
    return newHead;
}

void freeList(Node*& head) {
    while (head) {
        Node* t = head;
        head = head->next;
        delete t;
    }
}

/* ===== RANDOM DATA GENERATION ===== */
string firstNamesMale[] = { "Muhammad","Ahmed","Ali","Omar","Hassan","Hussein","Yousuf","Ibrahim" };
string firstNamesFemale[] = { "Fatima","Aisha","Maryam","Zainab","Khadija","Hafsa","Ruqayyah","Sana" };
string lastNames[] = { "Khan","Ahmed","Ali","Hassan","Shah","Malik","Hussain" };
string departments[] = { "CSE","EEE","MEC","CIV","ARC","CHE","BBA","ECO","PHY","MAT" };

double generateCGPA() { return 2.0 + (rand() % 201) / 100.0; }
int generateCredits(int semester) { return 15 + rand() % 41; }
string generateName() { 
    if(rand()%2==0) return firstNamesMale[rand()%8] + " " + lastNames[rand()%7]; 
    else return firstNamesFemale[rand()%8] + " " + lastNames[rand()%7]; 
}
int generateSemester() { return 1 + rand() % 8; }
string generateDept() { return departments[rand()%10]; }
int generateYear() { return 2015 + rand()%9; }

void generateDataFile(const string& filename,int n){
    ofstream out(filename);
    if(!out){ cout<<"Cannot create file\n"; exit(1);}
    out << n << endl;
    for(int i=0;i<n;i++){
        int id = 200001 + i;
        string name = generateName();
        string dept = generateDept();
        int sem = generateSemester();
        double cgpa = generateCGPA();
        int credits = generateCredits(sem);
        int year = generateYear();
        out << id << " " << name << " " << dept << " " << sem << " "
            << fixed << setprecision(2) << cgpa << " "
            << credits << " " << year << endl;
    }
}

/* ===== READ DATA FILE ===== */
Node* readDataFile(const string& filename) {
    ifstream in(filename);
    if(!in){ cout<<"Cannot open file\n"; exit(1);}
    int total;
    in >> total;
    Node* head = nullptr;
    while(!in.eof()){
        Student s;
        in >> s.id;
        in.ignore();
        string first,last;
        in >> first >> last;
        s.name = first + " " + last;
        in >> s.dept >> s.semester >> s.cgpa >> s.credits >> s.year;
        append(head,s);
    }
    return head;
}

/* ===== SORTING FUNCTIONS ===== */
// Bubble sort by CGPA desc, Credits desc
void bubbleSortCGPA(Node* head){
    if(!head) return;
    bool swapped;
    do{
        swapped = false;
        Node* cur = head;
        while(cur->next){
            if( (cur->data.cgpa < cur->next->data.cgpa) ||
                (cur->data.cgpa == cur->next->data.cgpa && cur->data.credits < cur->next->data.credits)){
                swap(cur->data, cur->next->data);
                swapped = true;
            }
            cur = cur->next;
        }
    } while(swapped);
}

// Selection sort by Enrollment Year asc, then ID asc
void selectionSortYear(Node* head){
    for(Node* i=head;i;i=i->next){
        Node* minNode=i;
        for(Node* j=i->next;j;j=j->next){
            if(j->data.year<minNode->data.year ||
               (j->data.year==minNode->data.year && j->data.id<minNode->data.id))
                minNode=j;
        }
        swap(i->data,minNode->data);
    }
}

// Bubble sort by Dept asc, then Semester asc, CGPA desc
void bubbleSortDepartment(Node* head){
    if(!head) return;
    bool swapped;
    do{
        swapped=false;
        Node* cur=head;
        while(cur->next){
            if(cur->data.dept>cur->next->data.dept ||
              (cur->data.dept==cur->next->data.dept && cur->data.semester>cur->next->data.semester) ||
              (cur->data.dept==cur->next->data.dept && cur->data.semester==cur->next->data.semester && cur->data.cgpa<cur->next->data.cgpa)){
                swap(cur->data,cur->next->data);
                swapped=true;
            }
            cur=cur->next;
        }
    }while(swapped);
}

// Bubble sort alphabetically by name
void bubbleSortName(Node* head){
    if(!head) return;
    bool swapped;
    do{
        swapped=false;
        Node* cur=head;
        while(cur->next){
            if(cur->data.name>cur->next->data.name){
                swap(cur->data,cur->next->data);
                swapped=true;
            }
            cur=cur->next;
        }
    }while(swapped);
}

/* ===== FILE GENERATION ===== */
void generateRankedByCGPA(Node* head){
    Node* list=copyList(head);
    bubbleSortCGPA(list);
    ofstream out("ranked_by_cgpa.txt");
    out<<"Rank | ID     | Name              | Dept | Sem | CGPA | Credits | Year\n";
    int rank=1;
    for(Node* cur=list;cur;cur=cur->next){
        out<<setw(4)<<rank<<" | "
           <<cur->data.id<<" | "
           <<setw(17)<<cur->data.name<<" | "
           <<cur->data.dept<<"  | "
           <<cur->data.semester<<"  | "
           <<fixed<<setprecision(2)<<cur->data.cgpa<<" | "
           <<cur->data.credits<<" | "
           <<cur->data.year<<endl;
        rank++;
    }
    freeList(list);
}

void generateSortedByEnrollment(Node* head){
    Node* list=copyList(head);
    selectionSortYear(list);
    ofstream out("sorted_by_enrollment.txt");
    int curYear=0; double sum=0; int count=0;
    for(Node* cur=list;cur;cur=cur->next){
        if(cur->data.year!=curYear){
            if(count>0) out<<"Average CGPA: "<<fixed<<setprecision(2)<<sum/count<<endl<<endl;
            curYear=cur->data.year; sum=0; count=0;
            out<<"Enrollment Year "<<curYear<<":\n";
        }
        out<<cur->data.id<<" "<<cur->data.name<<" "<<cur->data.dept<<" "
           <<cur->data.semester<<" "<<cur->data.cgpa<<" "<<cur->data.credits<<endl;
        sum+=cur->data.cgpa; count++;
    }
    if(count>0) out<<"Average CGPA: "<<fixed<<setprecision(2)<<sum/count<<endl;
    freeList(list);
}

void generateDepartmentAnalysis(Node* head){
    Node* list=copyList(head);
    bubbleSortDepartment(list);
    ofstream out("department_analysis.txt");
    string curDept="";
    int total=0, sumCredits=0; double sumCGPA=0, minCGPA=4.0, maxCGPA=0;
    for(Node* cur=list;cur;cur=cur->next){
        if(cur->data.dept!=curDept){
            if(curDept!=""){
                out<<"Total Students: "<<total<<" Average CGPA: "<<fixed<<setprecision(2)<<sumCGPA/total
                   <<" Max CGPA: "<<maxCGPA<<" Min CGPA: "<<minCGPA
                   <<" Avg Credits: "<<sumCredits/total<<endl<<endl;
            }
            curDept=cur->data.dept; total=0; sumCGPA=0; sumCredits=0; minCGPA=4.0; maxCGPA=0;
            out<<"Department "<<curDept<<":\n";
        }
        out<<cur->data.id<<" "<<cur->data.name<<" "<<cur->data.semester<<" "<<cur->data.cgpa<<" "<<cur->data.credits<<endl;
        total++; sumCGPA+=cur->data.cgpa; sumCredits+=cur->data.credits;
        if(cur->data.cgpa<minCGPA) minCGPA=cur->data.cgpa;
        if(cur->data.cgpa>maxCGPA) maxCGPA=cur->data.cgpa;
    }
    if(total>0) out<<"Total Students: "<<total<<" Average CGPA: "<<fixed<<setprecision(2)<<sumCGPA/total
                   <<" Max CGPA: "<<maxCGPA<<" Min CGPA: "<<minCGPA
                   <<" Avg Credits: "<<sumCredits/total<<endl;
    freeList(list);
}

void generatePerformanceTiers(Node* head){
    Node* list=copyList(head);
    bubbleSortName(list);
    ofstream out("performance_tiers.txt");
    string tiers[5] = {"Elite Tier","High Achievers","Good Standing","Satisfactory","Needs Improvement"};
    Node* cur=list;
    int total=0, counts[5]={0};
    // Count total students
    for(Node* t=list;t;t=t->next) total++;
    // Print tiers
    for(int i=0;i<5;i++){
        out<<tiers[i]<<":\n";
        for(cur=list;cur;cur=cur->next){
            double cg = cur->data.cgpa;
            if((i==0 && cg>=3.7) ||
               (i==1 && cg>=3.3 && cg<3.7) ||
               (i==2 && cg>=3.0 && cg<3.3) ||
               (i==3 && cg>=2.5 && cg<3.0) ||
               (i==4 && cg<2.5)){
                out<<cur->data.id<<" "<<cur->data.name<<" "<<cur->data.dept<<" "<<cur->data.cgpa<<endl;
                counts[i]++;
            }
        }
        out<<"Count: "<<counts[i]<<" Percentage: "<<fixed<<setprecision(2)<<(double)counts[i]/total*100<<"%\n\n";
    }
    freeList(list);
}

/* ===== MAIN ===== */
int main(){
    srand(time(0));
    generateDataFile("students_data.txt",50); // Generate 50 random students
    Node* head = readDataFile("students_data.txt");
    generateRankedByCGPA(head);
    generateSortedByEnrollment(head);
    generateDepartmentAnalysis(head);
    generatePerformanceTiers(head);
    freeList(head);
    cout<<"All files generated successfully.\n";
    return 0;
}
