#include<iostream>
using namespace std 
void Solve(){
    string IPAddr;
    string networkAddr = "";
    int n;
    string s;
    cout << "Enter IP Address: ";
    cin >> IPAddr;
    cout << "Enter number of subnets: ";
    cin >> n;
    int i = 0;
    while(IPAddr[i] != '.'){
        networkAddr += IPAddr[i];
        i++;
    }
    cout << endl;
    cout << networkAddr << endl;
    if (stoi(networkAddr) <= 127){
        cout << "Class: A" << endl;
        cout << "Subnet Mask: 255.0.0.0";
    }
    else if (128 <= stoi(networkAddr) && stoi(networkAddr) <= 191){
        cout << "Class: B" << endl;
        cout << "Subnet Mask: 255.255.0.0";
    }
    else if (192 <= stoi(networkAddr) && stoi(networkAddr) <= 223){
        cout << "Class: C" << endl;
        cout << "Subnet Mask: 255.255.255.0";
    }
    else if (224 <= stoi(networkAddr) && stoi(networkAddr) <= 239){
        cout << "Class: D";
    }
    else{
        cout << "Class: E";
    }
    int bits = 1;
    while(pow(2, bits) < n){
        bits++;
    }
    int hostIndex;
    int count = 2;
    for (int i = 0; i < IPAddr.size(); i++){
        if (IPAddr[i] == '.'){
            if (count == 0){
                hostIndex = i;
            }else{
                count--;
            }
        }
    }
    int subnetSize = pow(2, 8 - bits) - 1;
    int CIDR = 24 + bits;
    cout << endl;
    for (int i = 0; i < n; i++){
        cout << "\nSubnet " << i+1 << ": " << IPAddr << "/" << CIDR << " - ";
        int prevHost;
        string temp;
        for (int j = hostIndex+1; j < IPAddr.size(); j++){
            temp += IPAddr[j];
        }
        prevHost = stoi(temp);
        IPAddr.erase(hostIndex+1);
        IPAddr += to_string(prevHost+subnetSize);
        cout << IPAddr << "/" << CIDR;
        prevHost++;
        IPAddr.erase(hostIndex+1);
        IPAddr += to_string(prevHost+subnetSize);
    }
    
    return;
}