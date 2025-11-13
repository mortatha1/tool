#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstdio>
#include <vector>
#include <ctime>
#include <string>
#include <limits>
using namespace std;
using std::string;
int exit1 = 0;
//---------------------------
struct stMetasploit
{
	string Moudule = " ";
	string rHOST = " ";
	string payload = " ";
	string lPORT = " ";
};
struct stNmap {
	string ip = " ";
	string hTTP = " ";
};
//-------0-------0---------0----------0----------0
void ChekSelectTool(string command);

void ChekSelectNmap(int Select, stNmap Nmap);

void ChekSelectMetaSploit(int Select, stMetasploit Meta);
//------------------METASPLOIT--------------------

void MetasploitUi()
{
	stMetasploit Meta;
	int Select = 0;
	while (true)
	{
		cout << "1.View all exploit\n";
		cout << "2.View all auxiliary\n";
		cout << "3.View all post\n";
		cout << "4.View all payload\n";
		cout << "-----set commonts-----" << endl;
		cout << "5.Set module\n";
		cout << "6.Set RHOST\n";
		cout << "7.Set payload\n";
		cout << "8.Set LPORT\n";
		cout << "9.Start Common\n";
		cout << "Select : ";
		cin >> Select;
		cout << endl;
		if (Select == 00)
		{
			break;
		}
		while (cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			cout << "Select From 1 to " << 9 << " : ";
			cin >> Select;
			cout << endl;
		}
		ChekSelectMetaSploit(Select, Meta);
	}
}

void ChekSelectMetaSploit(int Select, stMetasploit Meta)
{
	switch (Select)
	{
	case 1:
		system("msfconsole -q -x \"search type:exploit; exit \" ");
		break;
	case 2:
		system("msfconsole -q -x \"search type:auxiliary; exit \" ");
		break;
	case 3:
		system("msfconsole -q -x \"search type:post; exit \" ");
		break;
	case 4:
		system("msfconsole -q -x \"search type:payload; exit \" ");
		break;
		//---------------------COMMONTS------------------
	case 5:
		cout << "Enter Module : ";
		cin >> Meta.Moudule;
		break;
	case 6:
		cout << "Enter RHOST :";
		cin >> Meta.rHOST;
		break;
	case 7:
		cout << "Enter Payload : ";
		cin >> Meta.payload;
		break;
	case 8:
		cout << "Enter LPORT : ";
		cin >> Meta.lPORT;
		break;
	case 9:
		system(("msfconsole -q -x \"use " + string(Meta.Moudule) + "; " + "set RHOST  " + string(Meta.rHOST) + "; " + "set PAYLOAD " + string(Meta.payload) + "; " + "set LPORT " + string(Meta.lPORT) + "; " + "exploit").c_str());
		break;
	}
}
//------------------------------------------------
//--------------------NMAP------------------------

void NmapUi()
{
	stNmap Nmap;
	int Select = 0;
	cout << "1.Scan common ports and detect service versions\n";
	cout << "2.Quick host discovery on local network\n";
	cout << "3.UDP scan for DNS \n";
	cout << "4.OS detection + version detection\n";
	cout << "5.Run vulnerability-related NSE scripts\n";
	cout << "6.Fragment packets to try to evade simole inspection\n";
	cout << "Select : ";
	cin >> Select;
	while (cin.fail())
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "Select From 1 to " << 6 << " : ";
		cin >> Select;
	}
	ChekSelectNmap(Select, Nmap);
}

void ChekSelectNmap(int Select, stNmap Nmap)
{
	switch (Select)
	{
	case 1:
		cout << "Enter ip : ";
		cin >> Nmap.ip;
		system(("nmap -sS -sV -p 1-1000 " + string(Nmap.ip)).c_str());
		break;
	case 2:
		cout << "Enter ip : ";
		cin >> Nmap.ip;
		system(("nmap -sn " + string(Nmap.ip) + "/24").c_str());
		break;
	case 3:
		cout << "Enter ip : ";
		cin >> Nmap.ip;
		system(("nmap -sU -p 53 " + string(Nmap.ip)).c_str());
		break;
	case 4:
		cout << "Enter ip : ";
		cin >> Nmap.ip;
		system(("nmap -O -sV " + string(Nmap.ip)).c_str());
		break;
	case 5:
		cout << "Enter ip : ";
		cin >> Nmap.ip;
		system(("nmap --script vuln " + string(Nmap.ip)).c_str());
		break;
	case 6:
		cout << "Enter ip : ";
		cin >> Nmap.ip;
		system(("nmap -sV -oA myscan " + string(Nmap.ip)).c_str());
		break;
	case 7:
		cout << "Enter link : ";
		cin >> Nmap.hTTP;
		system(("nmap -f -p 80 " + string(Nmap.hTTP)).c_str());
		break;
	}
}
//------------------------------------------------

void HomeDisplay()
{
	string command = " ";
	bool SniperMode = false;
#ifdef _WIN32
	cout << "\033[31m" << "(*)" << "\033[43m" << " Some tools will not work well due to environmental incompatibility with them" << "\033[0m" << endl
		<< endl;
#endif
	while (true)
	{
		if (::exit1 == 99)
			break;
		if (SniperMode == true)
			cout << "\033[32m" << "-" << "\033[0m" << "\033[31m" << " sniper/" << "\033[0m" << "command" << " >";
		else
			cout << "\033[32m" << "-" << "\033[0m" << " command" << " >";


		getline(cin, command);

		if (command == "sniper mode")
			SniperMode = true;
		else if (command == "exit sniper mode")
			SniperMode = false;

		ChekSelectTool(command);
	}
}

//---------------------------------------------------------------------------------------

void ChekSelectTool(string command)
{
	if (command == "metasploit")
	{
		system("clear");
		MetasploitUi();
	}
	else if (command == "wireshark")
		system("sudo wireshark");
	else if (command == "nmap")
	{
		system("clear");
		NmapUi();
	}
	else if (command == "wifite") {
		system("clear");
		system("sudo wifite");
	}
	else if (command == "zphisher") {
		system("clear");
		system("cd zphisher");
		system("chmod +x zphisher.sh");
		system("sudo bash zphisher.sh");
	}
	else if (command == "myip")
		system("ifconfig");
	else if (command == "clear")
		system("clear");
	else if (command == "99")
		::exit1 = 99;
	else if (command == "sniper mode")
		command = " ";
	else if (command == "exit sniper mode")
		command = " ";
	else
		cout << "command not found :-(" << endl;
}

//--------------------------------------------------------------------------------------

void start()
{
	system("clear");
	// Update and upgrade the system
	int Update_Upgrade = system("sudo apt update && sudo apt upgrade -y");
	int installNmap = system("sudo apt install nmap -y");
	system("sudo apt install net-tools ");
	system("sudo apt install git");
	system("sudo apt install php");
	system("sudo git clone https://github.com/htr-tech/zphisher.git");
	system("sudo apt install python3");
	// List of popular tools to install
	const char* tools[] = {
		"metasploit-framework",   // Metasploit
		"burpsuite",              // Burp Suite
		"wireshark",              // Wireshark
		"aircrack-ng",            // Aircrack-ng
		"hydra",                  // Hydra
		"john",                   // John the Ripper
		"sqlmap",                 // SQLMap
		"nmap",                   // Nmap (already installed)
		"nikto",                  // Nikto
		"kali-tools-top10",       // Kali's Top 10 tools package
		"recon-ng",               // Recon-ng
		"dirb",                   // Dirb
		"theharvester",           // TheHarvester
		"proxychains",            // Proxychains
		"gobuster",               // Gobuster
		"zphisher",               // Zphisher
		"hcxdumptool",            // hcxdumptool (2222)
		"hcxpcapngtool"           // hcxpcapngtool (2222)
	};

	// Install each tool
	for (const char* tool : tools) {
		int installTool = system(("sudo apt install " + string(tool) + " -y").c_str());
		if (installTool == 0) {
			cout << endl << "\033[32m" << tool << " installed successfully :-)" << "\033[0m" << endl;
		}
		else {
			cout << endl << "\033[31m" << "Failed to install " << tool << " :-(" << "\033[0m" << endl;
		}
	}

	// Output result of update/upgrade
	if (Update_Upgrade == 0) {
		cout << "System updated and upgraded successfully :-)" << endl;
	}
	else {
		cout << "Update/Upgrade failed :-(" << endl;
	}

}

int main() {
#ifdef _WIN32
	system("wsl --install");
#endif
	start();
	cout << endl << endl;
	while (true)
	{
		HomeDisplay();
		if (::exit1 == 99)
		{
			system("clear");
			break;
		}
		else
			continue;

	}//while loop
	return 0;
}
