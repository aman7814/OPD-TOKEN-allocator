
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <ctime>
using namespace std;

// types ogf token:
enum TokenType { WALK_IN=1, ONLINE, FOLLOW_UP, PAID, EMERGENCY };

string getTypeString(TokenType type){
    switch(type){
        case WALK_IN: return "Walk-in";
        case ONLINE: return "Online";
        case FOLLOW_UP: return "Follow-up";
        case PAID: return "Paid";
        case EMERGENCY: return "Emergency";
        default: return "Unknown";
    }
}
//higher enum means higher priority:

int priorityLevel(TokenType type){ return (int)type; } 
//Data structure used:
struct Patient { int id; string name; TokenType type; };
struct Token { int tokenId; Patient patient; bool isActive; };
struct Slot{
    string time; int capacity; vector<Token> assignedTokens;

    bool canAccept(TokenType type){
        int currentCount=0;
        for(const auto &t: assignedTokens) if(t.isActive) currentCount++;
        if(type==EMERGENCY) return currentCount<(capacity+1); 
        return currentCount<capacity;
    }
};
struct Doctor{ int id; string name; string specialty; vector<Slot> slots; };

class OPDEngine{
private:
    vector<Doctor> doctors;
    int patientIdCounter=1, tokenIdCounter=100;

public:
    vector<Patient> waitlist;

    OPDEngine(){ initializeDoctors(); }

    void initializeDoctors(){
        vector<string> names={"Dr. Kumar","Dr. Kushawaha","Dr. Sharma"};
        vector<string> specs={"Cardiology","Neurology","General"};
        for(int i=0;i<3;i++){
            Doctor d; d.id=i+1; d.name=names[i]; d.specialty=specs[i];
            int h=9, m=0;
            for(int s=0;s<12;s++){
                Slot slot; slot.capacity=1;
                slot.time=(h<10?"0":"")+to_string(h)+":"+(m<10?"0":"")+to_string(m);
                d.slots.push_back(slot);
                m+=20; if(m>=60){h++; m=0;}
            }
            doctors.push_back(d);
        }
    }

    bool bookToken(string patientName, TokenType type, bool silent=false){
        for(const auto &w: waitlist) if(w.name==patientName){ if(!silent) cout<<"Already in waitlist\n"; return false;}
        Patient p={patientIdCounter++, patientName, type};
        for(auto &doc: doctors){
            for(auto &slot: doc.slots){
                if(slot.canAccept(type)){
                    Token t={tokenIdCounter++, p, true};
                    slot.assignedTokens.push_back(t);
                    if(!silent){
                        cout<<"\nAllocated Token T-> "<<t.tokenId<<" "<<p.name<<" at "<<slot.time<<" with "<<doc.name<<" ("<<getTypeString(type)<<")\n";
                    }
                    return true;
                }
            }
        }
        addToWaitlist(p,silent);
        return false;
    }

    void addToWaitlist(Patient p, bool silent){
        waitlist.push_back(p);
        sort(waitlist.begin(),waitlist.end(),[](const Patient &a, const Patient &b){return priorityLevel(a.type)>priorityLevel(b.type);});
        if(!silent) cout<<"\n Waiting List "<<p.name<<" added at position "<<waitlist.size()<<"\n";
    }

    bool cancelToken(int tokenID){
        for(auto &doc: doctors){
            for(auto &slot: doc.slots){
                for(auto it=slot.assignedTokens.begin(); it!=slot.assignedTokens.end(); ++it){
                    if(it->tokenId==tokenID){
                        cout<<"\n Token cancelled T-> "<<tokenID<<"\n";
                        it=slot.assignedTokens.erase(it);
                        if(!waitlist.empty()){
                            Patient nextP=waitlist.front(); waitlist.erase(waitlist.begin());
                            Token t={tokenIdCounter++, nextP, true};
                            slot.assignedTokens.push_back(t);
                            cout<<" Reallocated "<<nextP.name<<" assigned to slot "<<slot.time<<" with "<<doc.name<<"\n";
                        }
                        return true;
                    }
                }
            }
        }
        cout<<"\nToken ID "<<tokenID<<" not found\n";
        return false;
    }

    void markNoShow(int tokenID){
        for(auto &doc: doctors){
            for(auto &slot: doc.slots){
                for(auto &t: slot.assignedTokens){
                    if(t.tokenId==tokenID && t.isActive){
                        t.isActive=false;
                        cout<<"Token is not shownn T-> "<<tokenID<<"\n";
                        if(!waitlist.empty()){
                            Patient nextP=waitlist.front(); waitlist.erase(waitlist.begin());
                            Token newT={tokenIdCounter++, nextP, true};
                            slot.assignedTokens.push_back(newT);
                            cout<<"Reallocated "<<nextP.name<<" assigned to slot "<<slot.time<<" with "<<doc.name<<"\n";
                        }
                        return;
                    }
                }
            }
        }
    }

    void displayDashboard(){
        cout<<"\n->->->->->->-> OPD DASHBOARD <-<-<-<-<-<-<-\n";
        for(const auto &doc: doctors){
            cout<<left<<setw(12)<<doc.name<<" || ";
            int filled=0; for(const auto &s: doc.slots) for(const auto &t: s.assignedTokens) if(t.isActive) filled++;
            cout<<"["; for(int i=0;i<12;i++){if(i<filled) cout<<"*"; else cout<<"."; } cout<<"] "<<filled<<"/12 Slots\n";
            for(const auto &s: doc.slots){
                cout<<"   "<<s.time<<" : ";
                if(s.assignedTokens.empty()) cout<<"Empty\n";
                else for(const auto &t: s.assignedTokens) if(t.isActive) cout<<t.patient.name<<"("<<getTypeString(t.patient.type)<<") ";
                cout<<"\n";
            }
        }
        cout<<"Waitlist: "<<waitlist.size()<<"\n";
        for(int i=0;i<waitlist.size();i++) cout<<"   "<<i+1<<". "<<waitlist[i].name<<"("<<getTypeString(waitlist[i].type)<<")\n";
        cout<<"===============================================\n";
    }

    vector<Doctor> getDoctors(){ return doctors; }
    vector<Patient> getWaitlist(){ return waitlist; }

   //test case: 
    void simulateOPDDay(){
        srand(time(0));
        string patientNames[10]={"shail ","aman ","lakshay ","vivek ","nitesh ","utkarsh ","akshit ","aryan ","kumari ","prajapati "};
        TokenType types[5]={WALK_IN, ONLINE, FOLLOW_UP, PAID, EMERGENCY};
        for(int i=0;i<30;i++){
            string name=patientNames[rand()%10]+to_string(i);
            TokenType t=types[rand()%5];
            bookToken(name,t,true);
        }
        for(int i=101;i<106;i++) cancelToken(i);
        for(int i=106;i<111;i++) markNoShow(i);
        displayDashboard();
    }
};

int main(){
    OPDEngine engine;
    int choice;
    while(true){
        cout<<"\n1.Book Token  2.Cancel Token  3.Dashboard  4.Simulate OPD Day  5.Exit\nSelect: ";
        if(!(cin>>choice)){ cout<<"Invalid input\n"; cin.clear(); cin.ignore(numeric_limits<streamsize> ::max(),'\n'); continue; }
        if(choice==1){
            string name; int typeInt;
            cout<<"Name: "; cin>>name;
            cout<<"Type (1:Walk 2:Online 3:FollowUp 4:Paid 5:Emerg): "; cin>>typeInt;
            if(typeInt<1||typeInt>5){ cout<<" Invalid Type\n"; continue;}
            engine.bookToken(name,(TokenType)typeInt);
        } else if(choice==2){
            int tid; cout<<"Token ID: "; if(cin>>tid) engine.cancelToken(tid); else {cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n');}
        } else if(choice==3) engine.displayDashboard();
        else if(choice==4) engine.simulateOPDDay();
        else if(choice==5) break;
    }
    return 0;
}