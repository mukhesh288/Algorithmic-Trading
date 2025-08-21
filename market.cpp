#include "market.h"
#include <iostream>
#include <fstream>       
#include <cstring>      
#include <string>       
#include <cmath>        
#include <vector>       
using namespace std;

struct stock {
    char* key=NULL; 
    char* key1=NULL;//sorted
    int price=0; //1
    char sellorbuy;
    int starttime; //2
    int endtime; 
    char*personname=NULL; //3
    int totalquantity;
    int quantityremained; 
};
struct EOD {
    int Total_bought=0;
    int Total_sold=0;
    int net_transfer=0; 
    char*personname=NULL;
};
int Total_Amount_of_Money_Transferred=0;
int Number_of_Completed_Trades=0;
int Number_of_Shares_Traded=0;
vector <EOD> allnames;
void endofday(int number_of_shares,int price,char*personmaesold,char*personamebought){
    Number_of_Completed_Trades++;
    Number_of_Shares_Traded+=number_of_shares;
    Total_Amount_of_Money_Transferred+=price*number_of_shares;
    int i=0;
    for(i=0;i<allnames.size();i++){
        if(strcmp(allnames[i].personname,personamebought)==0){
            allnames[i].Total_bought+=number_of_shares;
            allnames[i].net_transfer-=price*number_of_shares;break;
        }
    }
    if(i==allnames.size()){
        allnames.push_back({number_of_shares,0,-1*price*number_of_shares,personamebought});
    }
    i=0;
    for(i=0;i<allnames.size();i++){
        if(strcmp(allnames[i].personname,personmaesold)==0){
            allnames[i].Total_sold+=number_of_shares;
            allnames[i].net_transfer+=price*number_of_shares;break;
        }
    }
    if(i==allnames.size()){
        allnames.push_back({0,number_of_shares,price*number_of_shares,personmaesold});
    }
}
class Dictionary {
 private:
    vector<stock> allstocks;
 public:
  
  Dictionary(){ 
  }; 

  vector<stock*> get(char key[],int starttime){
    vector<stock*> a;
    a.clear();
    int j=0;
    while(j<allstocks.size()){
    if(allstocks[j].quantityremained<0){
        del(j);
        j--;
        //remove the stock
        //iterator
    }
    else if(!(allstocks[j].starttime<=starttime<=allstocks[j].endtime)){
        del(j);
        j--;
        //remove the stock
        //iterator 
    }
    else if(strcmp(allstocks[j].key,key)==0){
        a.push_back(&allstocks[j]);}j++;
                }
      return a;}

  void put(struct stock e){
    allstocks.push_back(e);
  }

  void del(int index){
    swap(allstocks[index],allstocks[allstocks.size()-1]);
    allstocks.pop_back();
  }
};
vector<char*> conversion(char* key){
    int i=0;
    vector<char*>b;
    //cout<<1<<endl;
    while(true){
    int j=0;
    char* a=new char[10000];
    while(key[i]!=' '){
        a[j]=key[i];
        i++;j++;
        if(key[i]=='\0'){
            return b;
        }
    }
    i++;
    //cout<<a<<endl;
    while(key[i]!=' '){
            a[j]=key[i];
            i++;j++;
        if(key[i]=='\0'){
            //cout<<a<<endl;
            b.push_back(a);
            return b;
        }
    }
    i++;
    b.push_back(a);
    }
}
void merge(vector<char*>& A, vector<char*>& B1, vector<char*>& B2, int n1, int n2){
int cB1, cB2, cA; cB1 = cB2 = cA = 0;
while (cB1 < n1 && cB2 < n2){
	if (strcmp(B1[cB1],B2[cB2])<0){A[cA++] = B1[cB1++];} 
	else if (strcmp(B1[cB1],B2[cB2])>0){A[cA++] = B2[cB2++];}
	else { A[cA++] = B1[cB1++]; A[cA++] = B2[cB2++];} 
}
while(cB1 < n1) A[cA++] = B1[cB1++];
while(cB2 < n2) A[cA++] = B2[cB2++];

}
void mergesort (vector<char*> &A,int n){
if (n > 1){
		vector<char*> B1(n/2);
        vector<char*> B2(n-n/2); 
for (int i=0;i<n/2;i++) { B1[i] = A[i]; }
for (int i=n/2;i<n;i++) { B2[i-n/2] = A[i]; }
	mergesort(B1,n/2); mergesort (B2,n-n/2);
		merge(A,B1,B2,n/2,n-n/2);
}}
char* finalsort(char* key){//cout<<1<<endl;
    vector<char*> b;
    b=conversion(key);
    if(b.size()==0){
        return NULL;
    }
       // cout<<b[0]<<b[1]<<b[2]<<endl;
    mergesort(b,b.size());
    char*final=new char[10000];
    int j=0;
    for(int i=0;i<b.size();i++){int k=0;
    while(b[i][k]!='\0'){
    final[j]=b[i][k];
    k++;j++;}}
    return final;

}
void merge(vector<stock*>& A, vector<stock*>& B1, vector<stock*>& B2, int n1, int n2,int useless){
int cB1, cB2, cA; cB1 = cB2 = cA = 0;
if(useless==1){
while (cB1 < n1 && cB2 < n2){
	if (B1[cB1]->price<B2[cB2]->price){A[cA++] = B1[cB1++];} 
	else if (B1[cB1]->price>B2[cB2]->price){A[cA++] = B2[cB2++];}
	else { A[cA++] = B1[cB1++]; A[cA++] = B2[cB2++];} 
}
while(cB1 < n1) A[cA++] = B1[cB1++];
while(cB2 < n2) A[cA++] = B2[cB2++];}
if(useless==2){
while (cB1 < n1 && cB2 < n2){
	if (B1[cB1]->starttime<B2[cB2]->starttime){A[cA++] = B1[cB1++];} 
	else if (B1[cB1]->starttime>B2[cB2]->starttime){A[cA++] = B2[cB2++];}
	else { A[cA++] = B1[cB1++]; A[cA++] = B2[cB2++];} 
}
while(cB1 < n1) A[cA++] = B1[cB1++];
while(cB2 < n2) A[cA++] = B2[cB2++];}
if(useless==3){
while (cB1 < n1 && cB2 < n2){
	if (strcmp(B1[cB1]->personname,B2[cB2]->personname)<0){A[cA++] = B1[cB1++];} 
	else if (strcmp(B1[cB1]->personname,B2[cB2]->personname)>0){A[cA++] = B2[cB2++];}
	else { A[cA++] = B1[cB1++]; A[cA++] = B2[cB2++];} 
}
while(cB1 < n1) A[cA++] = B1[cB1++];
while(cB2 < n2) A[cA++] = B2[cB2++];}

}

void mergesort (vector<stock*> &A,int n,int useless){
if (n > 1){
		vector<stock*> B1(n/2);
        vector<stock*> B2(n-n/2); 
for (int i=0;i<n/2;i++) { B1[i] = A[i]; }
for (int i=n/2;i<n;i++) { B2[i-n/2] = A[i]; }
	mergesort(B1,n/2,useless); mergesort (B2,n-n/2,useless);
		merge(A,B1,B2,n/2,n-n/2,useless);
}
}
vector<stock*> findmax(vector<stock*>tradevalue,int starttime,int useless){//max such that quantitylive is >0 and arrival is between arrival and depature
        vector<stock*>b;
        //cout<<1<<endl;
        int k=-1;
        b.clear();
        mergesort(tradevalue,tradevalue.size(),useless);
        for(int i=tradevalue.size()-1;i>=0;i--){
            if(tradevalue[i]->quantityremained>0 && tradevalue[i]->starttime<=starttime && starttime<=tradevalue[i]->endtime){
                k=i;
                break;
            }
        }
        //cout<<k<<e ndl;
        if(k!=-1){

        for(int i=k;i>=0;i--){//cout<<1<<endl;
        if(tradevalue[k]->price==tradevalue[i]->price){//cout<<1<<endl;
            if(tradevalue[i]->quantityremained>0 && tradevalue[i]->starttime<=starttime && starttime<=tradevalue[i]->endtime){
            b.push_back(tradevalue[i]);}
        }
        else{
            break;
        }
        }}
        //cout<<1<<endl;
        return b;
}
vector<stock*> findmin(vector<stock*>tradevalue,int starttime,int useless){//max such that quantitylive is >0 and arrival is between arrival and depature
        vector<stock*>b;
        //cout<<1<<endl;
        int k=-1;
        b.clear();
        mergesort(tradevalue,tradevalue.size(),useless);
        for(int i=0;i<=tradevalue.size()-1;i++){
            if(tradevalue[i]->quantityremained>0 && tradevalue[i]->starttime<=starttime && starttime<=tradevalue[i]->endtime){
                k=i;
                break;
            }
        }
        //cout<<k<<endl;
        if(k!=-1){
        if(useless==1){//cout<<1<<endl;
        for(int i=k;i<=tradevalue.size()-1;i++){
        if(tradevalue[k]->price==tradevalue[i]->price){
            if(tradevalue[i]->quantityremained>0 && tradevalue[i]->starttime<=starttime && starttime<=tradevalue[i]->endtime){//out<<1<<endl;
            b.push_back(tradevalue[i]);}
        }
        else{
            break;
        }
        }
        }
        else if(useless==2){
            for(int i=k;i<=tradevalue.size()-1;i++){
        if(tradevalue[k]->starttime==tradevalue[i]->starttime){
            if(tradevalue[i]->quantityremained>0 && tradevalue[i]->starttime<=starttime && starttime<=tradevalue[i]->endtime){
            b.push_back(tradevalue[i]);}
        }
        else{
            break;
        }
        }
        }
        else{//cout<<1<<endl;
        for(int i=k;i<=tradevalue.size()-1;i++){
        if(strcmp(tradevalue[k]->personname,tradevalue[i]->personname)==0){//cout<<1<<endl;
            if(tradevalue[i]->quantityremained>0 && tradevalue[i]->starttime<=starttime && starttime<=tradevalue[i]->endtime){
            b.push_back(tradevalue[i]);}
        }
        else{
            break;
        }
        }
        }}
        return b;
}
void checkalltrades(char* &key,int &price,char &sellorbuy,int &starttime,int &endtime,char*&personname,int &totalquantity,int &quantityremained,Dictionary &sellstocks,Dictionary &buystocks,char* &key1){
    stock putting;
    vector <stock*> tradevalue;
    if(sellorbuy=='s'){//cout<<1<<'s'<<endl;
                    if(quantityremained>0){
                    tradevalue=buystocks.get(key,starttime);}
                    //cout<<tradevalue.size()<<'s'<<endl;
                    if(tradevalue.size()==0){
                        // putting.endtime=endtime;
                        // putting.key=key;
                        // putting.personname=personname;
                        // putting.price=price;
                        // putting.quantityremained=quantityremained;
                        // putting.sellorbuy=sellorbuy;
                        // putting.starttime=starttime;
                        // putting.totalquantity=totalquantity;
                        // sellstocks.put(putting);
                        //cout<<1<<endl;
                    }
                    else{//cout<<11<<endl;
                        vector<stock*> maxes;
                        maxes=findmax(tradevalue,starttime,1);//maxes array will contain maxes of
                        //cout<<11<<endl;
                        if(maxes.size()==0){//cout<<11<<endl;
                            // putting.endtime=endtime;
                            // putting.key=key;
                            // putting.personname=personname;
                            // putting.price=price;
                            // putting.quantityremained=quantityremained;
                            // putting.sellorbuy=sellorbuy;
                            // putting.starttime=starttime;
                            // putting.totalquantity=totalquantity;
                            // sellstocks.put(putting);
                        }
                        else{//cout<<11<<endl;
                        if(maxes[0]->price>=price){//cout<<1<<endl;
                        //trade happens
                        //check the size
                        if(maxes.size()==1){//cout<<1<<endl;
                            if(maxes[0]->quantityremained>=quantityremained){
                                maxes[0]->quantityremained-=quantityremained;
                                //cout<<quantityremained<<endl;
                                cout<<maxes[0]->personname<<" purchased "<<quantityremained<<" share of "<<key1<<" from "<<personname<<" for $"<<maxes[0]->price<<"/share"<<endl;
                                endofday(quantityremained,maxes[0]->price,personname,maxes[0]->personname);
                                quantityremained=0;
                                }//update quantity remained
                            else{
                                quantityremained-=maxes[0]->quantityremained;//possibility for another trade
                                cout<<maxes[0]->personname<<" purchased "<<maxes[0]->quantityremained<<" share of "<<key1<<" from "<<personname<<" for $"<<maxes[0]->price<<"/share"<<endl;
                                endofday(maxes[0]->quantityremained,maxes[0]->price,personname,maxes[0]->personname);
                                maxes[0]->quantityremained=0;
                                // putting.endtime=endtime;
                                // putting.key=key;
                                // putting.personname=personname;
                                // putting.price=price;
                                // putting.quantityremained=quantityremained;
                                // putting.sellorbuy=sellorbuy;
                                // putting.starttime=starttime;
                                // putting.totalquantity=totalquantity;
                                // sellstocks.put(putting);
                                checkalltrades(key,price,sellorbuy,starttime,endtime,personname,totalquantity,quantityremained,sellstocks,buystocks,key1);
                                
                            }
                        }
                        else{//cout<<1<<endl;
                            vector<stock*> mintime;
                            mintime=findmin(maxes,starttime,2);//timeleast
                            //cout<<mintime.size();
                            if(mintime.size()==1){//cout<<1<<endl;
                                if(mintime[0]->quantityremained>=quantityremained){
                                mintime[0]->quantityremained-=quantityremained;
                                cout<<mintime[0]->personname<<" purchased "<<quantityremained<<" share of "<<key1<<" from "<<personname<<" for $"<<mintime[0]->price<<"/share"<<endl;
                                endofday(quantityremained,mintime[0]->price,personname,mintime[0]->personname);
                                quantityremained=0;
                                }//update quantity remained
                            else{
                                quantityremained-=mintime[0]->quantityremained;//possibility with another trade
                                cout<<mintime[0]->personname<<" purchased "<<mintime[0]->quantityremained<<" share of "<<key1<<" from "<<personname<<" for $"<<mintime[0]->price<<"/share"<<endl;
                                endofday(mintime[0]->quantityremained,mintime[0]->price,personname,mintime[0]->personname);
                                mintime[0]->quantityremained=0;
                                // putting.endtime=endtime;
                                // putting.key=key;
                                // putting.personname=personname;
                                // putting.price=price;
                                // putting.quantityremained=quantityremained;
                                // putting.sellorbuy=sellorbuy;
                                // putting.starttime=starttime;
                                // putting.totalquantity=totalquantity;
                                // sellstocks.put(putting);
                                checkalltrades(key,price,sellorbuy,starttime,endtime,personname,totalquantity,quantityremained,sellstocks,buystocks,key1);
                                
                            }
                            }
                            else{//cout<<1<<endl;
                            //cout<<mintime.size()<<'p'<<endl;
                                vector<stock*> minalpha;
                                minalpha=findmin(mintime,starttime,3);//timeleast
                                if(minalpha.size()==1){//cout<<1<<endl;
                                if(minalpha[0]->quantityremained>=quantityremained){
                                minalpha[0]->quantityremained-=quantityremained;
                                cout<<minalpha[0]->personname<<" purchased "<<quantityremained<<" share of "<<key1<<" from "<<personname<<" for $"<<minalpha[0]->price<<"/share"<<endl;
                                endofday(quantityremained,minalpha[0]->price,personname,minalpha[0]->personname);
                                quantityremained=0;
                                }//update quantity remained
                            else{
                                quantityremained-=minalpha[0]->quantityremained;//possibility with another trade
                                cout<<minalpha[0]->personname<<" purchased "<<minalpha[0]->quantityremained<<" share of "<<key1<<" from "<<personname<<" for $"<<minalpha[0]->price<<"/share"<<endl;
                                endofday(minalpha[0]->quantityremained,minalpha[0]->price,personname,minalpha[0]->personname);
                                minalpha[0]->quantityremained=0;
                                // putting.endtime=endtime;
                                // putting.key=key;
                                // putting.personname=personname;
                                // putting.price=price;
                                // putting.quantityremained=quantityremained;
                                // putting.sellorbuy=sellorbuy;
                                // putting.starttime=starttime;
                                // putting.totalquantity=totalquantity;
                                // sellstocks.put(putting);
                                checkalltrades(key,price,sellorbuy,starttime,endtime,personname,totalquantity,quantityremained,sellstocks,buystocks,key1);
                                
                            }
                            }
                            }
                            //update quantity remained
                        }
                        }
                        else{
                            // putting.endtime=endtime;
                            // putting.key=key;
                            // putting.personname=personname;
                            // putting.price=price;
                            // putting.quantityremained=quantityremained;
                            // putting.sellorbuy=sellorbuy;
                            // putting.starttime=starttime;
                            // putting.totalquantity=totalquantity;
                            // sellstocks.put(putting);//trade does not happen
                        }
                        }
                    }
                }
                if(sellorbuy=='b'){//cout<<1<<key1<<endl;
                    if(quantityremained>0){
                    tradevalue=sellstocks.get(key,starttime);}
                    //cout<<tradevalue.size()<<key1<<endl;
                    if(tradevalue.size()==0){
                        // putting.endtime=endtime;
                        // putting.key=key;
                        // putting.personname=personname;
                        // putting.price=price;
                        // putting.quantityremained=quantityremained;
                        // putting.sellorbuy=sellorbuy;
                        // putting.starttime=starttime;
                        // putting.totalquantity=totalquantity;
                        // buystocks.put(putting);
                        //cout<<1<<endl;
                    }
                    else{
                        vector<stock*> maxes;
                        //cout<<tradevalue.size()<<endl;
                        // if(tradevalue.size()==4){
                        // cout<<tradevalue[0]->totalquantity<<tradevalue[1]->totalquantity<<tradevalue[2]->totalquantity<<tradevalue[3]->totalquantity<<endl;}
                        maxes=findmin(tradevalue,starttime,1);//maxes array will contain maxes of
                        // if(maxes.size()==3){
                        // cout<<maxes[0]->price<<maxes[1]->price<<maxes[2]->price<<endl;}
                        if(maxes.size()==0){
                            // putting.endtime=endtime;
                            // putting.key=key;
                            // putting.personname=personname;
                            // putting.price=price;
                            // putting.quantityremained=quantityremained;
                            // putting.sellorbuy=sellorbuy;
                            // putting.starttime=starttime;
                            // putting.totalquantity=totalquantity;
                            // buystocks.put(putting);
                        }
                        else{
                        //cout<<maxes.size()<<endl;
                        if(maxes[0]->price<=price){//cout<<key1<<endl;
                        //trade happens
                        //check the size
                        if(maxes.size()==1){//cout1<<endl;
                            if(maxes[0]->quantityremained>=quantityremained){
                                maxes[0]->quantityremained-=quantityremained;
                                //cout<<maxes[0]->quantityremained<<endl;
                                cout<<personname<<" purchased "<<quantityremained<<" share of "<<key1<<" from "<<maxes[0]->personname<<" for $"<<maxes[0]->price<<"/share"<<endl;
                                endofday(quantityremained,maxes[0]->price,maxes[0]->personname,personname);
                                quantityremained=0;
                                }//update quantity remained
                            else{//cout<<key<<endl;
                                quantityremained-=maxes[0]->quantityremained;//possibility for another trade
                                cout<<personname<<" purchased "<<maxes[0]->quantityremained<<" share of "<<key1<<" from "<<maxes[0]->personname<<" for $"<<maxes[0]->price<<"/share"<<endl;
                                endofday(maxes[0]->quantityremained,maxes[0]->price,maxes[0]->personname,personname);
                                maxes[0]->quantityremained=0;
                                // putting.endtime=endtime;
                                // putting.key=key;
                                // putting.personname=personname;
                                // putting.price=price;
                                // putting.quantityremained=quantityremained;
                                // putting.sellorbuy=sellorbuy;
                                // putting.starttime=starttime;
                                // putting.totalquantity=totalquantity;
                                // buystocks.put(putting);
                                checkalltrades(key,price,sellorbuy,starttime,endtime,personname,totalquantity,quantityremained,sellstocks,buystocks,key1);
                                
                            }
                        }
                        else{//cout<<1<<endl;
                        //cout<<key1<<endl;
                            vector<stock*> mintime;
                            //cout<<maxes.size();
                            //cout<<maxes[0]->starttime<<maxes[1]->starttime<<maxes[2]->starttime<<endl;
                            mintime=findmin(maxes,starttime,2);//timeleast
                            //cout<<mintime.size();
                            if(mintime.size()==1){//cout<<1<<endl;
                                if(mintime[0]->quantityremained>=quantityremained){
                                mintime[0]->quantityremained-=quantityremained;
                               //cout<<mintime[0]->quantityremained<<endl;
                                cout<<personname<<" purchased "<<quantityremained<<" share of "<<key1<<" from "<<mintime[0]->personname<<" for $"<<mintime[0]->price<<"/share"<<endl;
                                endofday(quantityremained,mintime[0]->price,mintime[0]->personname,personname);
                                quantityremained=0;
                                }//update quantity remained
                            else{
                                quantityremained-=mintime[0]->quantityremained;//possibility with another trade
                                cout<<personname<<" purchased "<<mintime[0]->quantityremained<<" share of "<<key1<<" from "<<mintime[0]->personname<<" for $"<<mintime[0]->price<<"/share"<<endl;
                                endofday(mintime[0]->quantityremained,mintime[0]->price,mintime[0]->personname,personname);
                                mintime[0]->quantityremained=0;
                                // putting.endtime=endtime;
                                // putting.key=key;
                                // putting.personname=personname;
                                // putting.price=price;
                                // putting.quantityremained=quantityremained;
                                // putting.sellorbuy=sellorbuy;
                                // putting.starttime=starttime;
                                // putting.totalquantity=totalquantity;
                                // buystocks.put(putting);
                                //cout<<key<<price<<endl;
                                checkalltrades(key,price,sellorbuy,starttime,endtime,personname,totalquantity,quantityremained,sellstocks,buystocks,key1);
                                
                            }
                            }
                            else{//cout<<1<<endl;
                            //cout<<mintime.size()<<'p'<<endl;
                                vector<stock*> minalpha;
                                minalpha=findmin(mintime,starttime,3);//timeleast
                                // if(minalpha.size()==1){//cout<<1<<endl;
                                if(minalpha[0]->quantityremained>=quantityremained){
                                minalpha[0]->quantityremained-=quantityremained;
                                cout<<personname<<" purchased "<<quantityremained<<" share of "<<key1<<" from "<<minalpha[0]->personname<<" for $"<<minalpha[0]->price<<"/share"<<endl;
                                endofday(quantityremained,minalpha[0]->price,minalpha[0]->personname,personname);
                                quantityremained=0;
                                }//update quantity remained
                            else{
                                quantityremained-=minalpha[0]->quantityremained;//possibility with another trade
                                cout<<personname<<" purchased "<<minalpha[0]->quantityremained<<" share of "<<key1<<" from "<<minalpha[0]->personname<<" for $"<<minalpha[0]->price<<"/share"<<endl;
                                endofday(minalpha[0]->quantityremained,minalpha[0]->price,minalpha[0]->personname,personname);
                                minalpha[0]->quantityremained=0;
                                // putting.endtime=endtime;
                                // putting.key=key;
                                // putting.personname=personname;
                                // putting.price=price;
                                // putting.quantityremained=quantityremained;
                                // putting.sellorbuy=sellorbuy;
                                // putting.starttime=starttime;
                                // putting.totalquantity=totalquantity;
                                // buystocks.put(putting);
                                checkalltrades(key,price,sellorbuy,starttime,endtime,personname,totalquantity,quantityremained,sellstocks,buystocks,key1);
                                
                            }
                            // }
                            }
                            //update quantity remained
                        }
                        }
                        else{//cout<<key<<endl;
                            // putting.endtime=endtime;
                            // putting.key=key;
                            // putting.personname=personname;
                            // putting.price=price;
                            // putting.quantityremained=quantityremained;
                            // putting.sellorbuy=sellorbuy;
                            // putting.starttime=starttime;
                            // putting.totalquantity=totalquantity;
                            // buystocks.put(putting);//trade does not happen
                        }
                        }
                    }
                }

}

market::market(int argc, char** argv)
{
	
}

void market::start()
{   //cout<<1<<endl;
    Dictionary sellstocks;
    Dictionary buystocks;
    stock putting;
    //vector <stock *> trade value;
    char* key;
    char* key1;
    int price=0;
    char sellorbuy;
    int starttime;
    int endtime;
    char*personname;
    int totalquantity;
    int quantityremained;
	std::ifstream inputFile("output.txt");
    if (!inputFile.is_open()) {
        std::cerr << "Error opening file." << std::endl; // Ret urn  an  enrro  r code
    }
    std::string line;
    int i=0;
    while (std::getline(inputFile, line)) {
        //cout<<line[0]<<e ndl;
        if(line[0]!='!'){//cout<<'1 b'<<endl;
            if(i!=0){
                int j=0;
                //cout<<1<<endl;
                while(line[j]!='\0') {

                    string starting;
                    while(line[j]!=' '){
                        starting+=line[j];
                    j++;
                    }
                    //cout<<starttim e<<endl;
                    starttime=stoi(starting);
                    j++;
                    //cout<<starttime<<endl;

                    int t=0;
                    personname = new char[10000];
                    while(line[j]!=' '){
                        personname[t]=line[j];
                        j++;t++;
                    }
                    j++;

                    if(line[j]=='S'){
                        sellorbuy='s';
                        j=j+5;
                    }
                    else{
                        sellorbuy='b';
                        j=j+4;
                    }
                     //cout<<sellorbuy<<endl;

                    t=0;
                    key = new char[10000];
                    key1 = new char[10000];
                    while(line[j+1]!='$'){
                        key[t]=line[j];
                        // cout<<message[k]<<endl;
                        j++;t++;
                    }
                    j=j+2;
                    //key1 contains non sorted
                    //key contains sorted
                    key1=key;
                    if(finalsort(key)!=NULL){
                    key=finalsort(key);}
                    //cout<<key1<<endl;
                    
                    //cout<<key<<endl;

                    string costofstock;
                    while(line[j+1]!='#'){
                        costofstock+=line[j];
                    j++;
                    }
                    j=j+2;
                    price=stoi(costofstock);

                    if(price<0){
                        price = -1*price;
                        if(sellorbuy=='s'){
                            sellorbuy='b';
                        }
                        else{
                            sellorbuy='s';
                        }
                    }

                    string quantityofstock;
                    while(line[j]!=' '){
                        quantityofstock+=line[j];
                    j++;
                    }
                    totalquantity=stoi(quantityofstock);
                    quantityremained=stoi(quantityofstock);
                    j++;

                    string endofstock;
                    while(line[j]!='\0'){
                        endofstock+=line[j];
                    j++;
                    }
                    endtime=stoi(endofstock);
                    if(endtime==-1){
                        endtime=~(1 << (sizeof(int) * 8 - 1));
                    }
                    else{
                    endtime=endtime+starttime;}


                }
                //pushing it into EOD
                for(i=0;i<allnames.size();i++){
                    if(strcmp(allnames[i].personname,personname)==0){
                        break;
                    }
                }
                if(i==allnames.size()){
                    allnames.push_back({0,0,0,personname});
                }
                checkalltrades(key,price,sellorbuy,starttime,endtime,personname,totalquantity,quantityremained,sellstocks,buystocks,key1);
                //cout<<'f'<<endl;
                if(sellorbuy=='s'){
                    if(quantityremained>0){
                            putting.endtime=endtime;
                            putting.key=key;
                            putting.key1=key1;
                            putting.personname=personname;
                            putting.price=price;
                            putting.quantityremained=quantityremained;
                            putting.sellorbuy=sellorbuy;
                            putting.starttime=starttime;
                            putting.totalquantity=totalquantity;
                            sellstocks.put(putting);//trade does not happen
                    }
                }
                else{
                    if(quantityremained>0){
                            
                            putting.endtime=endtime;
                            putting.key=key;
                            putting.key1=key1;
                            putting.personname=personname;
                            putting.price=price;
                            putting.quantityremained=quantityremained;
                            putting.sellorbuy=sellorbuy;
                            putting.starttime=starttime;
                            putting.totalquantity=totalquantity;
                            buystocks.put(putting);//trade does not happen
                    }
                }
                //cout<<'f'<<endl;

            }
            i++;
    }
    else{
        break;
    }
    }
    //printing EOD
    cout<<endl;
    cout<<"---End of Day---"<<endl;
    cout<<"Total Amount of Money Transferred: $"<<Total_Amount_of_Money_Transferred<<endl;
    cout<<"Number of Completed Trades: "<<Number_of_Completed_Trades<<endl;
    cout<<"Number of Shares Traded: "<<Number_of_Shares_Traded<<endl;
    for(int i=0;i<allnames.size();i++){
    cout<<allnames[i].personname<<" bought "<<allnames[i].Total_bought<<" and sold "<<allnames[i].Total_sold<<" for a net transfer of $"<<allnames[i].net_transfer<<endl;}
    inputFile.close();
}
