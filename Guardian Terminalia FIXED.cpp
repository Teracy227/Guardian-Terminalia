#include <iostream>
#include <fstream>
#include <string>
#include <chrono>   
#include <thread>
#include <iomanip>

using namespace std;

void slow_print(const string& message, int delay_ms) { 
 for (const char c : message) { 
  cout << c << flush; 
  this_thread::sleep_for(chrono::milliseconds(delay_ms));
 } 
} 

string semuacerita[100];
string battletext[100]; 

struct Monster {
    string name, desc;
    int hp, atk, gold;
};

struct allitems{
    string name;
    int quantity, value, price;
};

allitems items[18]{
    {"Dull Blade", 1, 2, 20},
    {"White Tassel", 1, 4, 50},
    {"Favonius Sword", 1, 7, 90},
    {"Aquila Favonia", 1, 10, 140},
    {"Engulfing Lightning", 1, 12, 180},
    {"Tulaytullah's Remembrance", 1, 14, 210},
    {"Primordial Jade Winged-Spear", 1, 17, 260},
    {"Astral Vulture's Crimson Plumage", 1, 19, 300},
    {"Mistsplitter Reforged", 1, 21, 350},
    {"Aqua Simulacra", 1, 23, 400},
    {"Red Doublet", 1, 2, 30},
    {"Bronze Armor", 1, 4, 70},
    {"Luminosity Plate", 1, 7, 120},
    {"Galaxy Tunic", 1, 10, 180},
    {"Sentinel's Armor", 1, 14, 240},
    {"Instant Lesser Healing Potion", 1, 25, 20},
    {"Carriable Healing Potion", 1, 50, 45},
    {"Instant Greater Healing Potion", 1, 100, 90},
};

Monster bosses[6] = {
    {"Goblin", "", 150, 0, 0},
    {"Shouki no Kami, The Prodigal", "", 240, 10, 100},
    {"Guardian of Apep's Oasis", "", 360, 17, 200},
    {"Iniquitous Baptist", "", 420, 19, 400},
    {"Stormterror", "", 500, 22, 800},
    {"La Signora", "", 620, 27, 2000}
};

struct Player {
    string name;
    int hp=200, maxHp=200, xp=0, gold=50;
    string wpnName="Tangan Kosong", armName="Baju Biasa";
    int wpnVal=0, armVal=0;
    int potions = 1;

    void stats() {
        cout << "\n\n===================== [" << name << "] =====================\nHP:" << hp << "/" << maxHp 
             << "\tG:" << gold << "\tPotions:" << potions << "\n"
             << "Perlengkapan: " << wpnName << " (+" << wpnVal << ") & " << armName << " (+" << armVal << ")\n\n";
    }
};

void sleep(Player& p) {
    cout << "\nZzz... Kamu merebahkan diri sejenak...\n";
    int healAmount = p.maxHp - p.hp;
    if (healAmount < 1) healAmount = 1; 
    p.hp += healAmount;
    if (p.hp > p.maxHp) p.hp = p.maxHp;
    cout << "Terbangun! HP pulih " << healAmount << ".\n";
}

void showIntro(string n) {
    slow_print(semuacerita[0], 10);
    cout<< endl;
    for(int i=42; i<52; i++){
        slow_print(semuacerita[i], 10);
        cout << endl; 
    }
}

bool typingAttack(int minIdx, int maxIdx, double timeLimit) {
    if (maxIdx > 99) maxIdx = 99; 
    
    int range = maxIdx - minIdx + 1;
    if (range <= 0) range = 1;
    
    int chosenIndex = minIdx + (rand() % range);
    string target = battletext[chosenIndex];

    if (target.empty()) target = "SERANG";

    cout << "\n[QTE] Ketik: '" << target << "' (" << fixed << setprecision(1) << timeLimit << " detik!)\n> ";
    
    auto start = chrono::steady_clock::now();
    string input; 
    cin >> input; 
    
    auto end = chrono::steady_clock::now();
    double elapsed = chrono::duration_cast<chrono::milliseconds>(end - start).count() / 1000.0;
    
    if (input == target && elapsed <= timeLimit) {
        cout << ">> SEMPURNA! (" << elapsed << "s) <<\n";
        return true;
    } else if (elapsed > timeLimit) {
        cout << ">> TERLAMBAT! (" << elapsed << "s) <<\n";
    } else {
        cout << ">> SALAH KETIK! <<\n";
    }
    return false;
}

void battle(Player& p, int s) {
    int c;
    if(s==0) {c=0; goto a;}; 
    
    cout << semuacerita[8] << endl;
    for(int i=1; i<=5; i++) cout << i << ". " << bosses[i].name << " (Rec Lv." << i << ")\n";
    cout << "0. Kembali > ";
    cin >> c;

    a:
    if (c < 0 || c > 5) return;
    Monster m = bosses[c];
    
    if (c == 0) c = 1;

    int minIndex = c * 10;
    int maxIndex = minIndex + 20;   
    double timeLimit = 5.0 - ((c - 1) * 0.5);

    if (c < 5) {
        double randomVar = ((rand() % 5) / 10.0) - 0.2; 
        timeLimit += randomVar;
    }

    cout << "\nMEMBURU " << m.name << "...\n\t" << m.desc << "\n";
    cout << "Tingkat Kesulitan: Waktu " << timeLimit << " detik!\n";
    
    while (p.hp > 0 && m.hp > 0) {
        cout << "\nHP Kamu: " << p.hp << " | " << m.name << ": " << m.hp <<
        "\n1. Serang (Ketik) 2. Potion 3. Kabur > ";
        int act; cin >> act;

        if (act == 1) {
            if (typingAttack(minIndex, maxIndex, timeLimit)) {
                int dmg = 15 + p.wpnVal;
                m.hp -= dmg;
                cout << "Hit! " << dmg << " dmg.\n";
            } else cout << "Serangan Meleset!\n";
        } else if (act == 2) {
            if (p.potions > 0) { p.potions--; p.hp = min(p.maxHp, p.hp+50); cout << "HP Pulih.\n"; }
            else cout << "Potion Habis!\n";
        } else if (act == 3) { 
            cout << "\nKamu berlari secepat kilat meninggalkan " << m.name << "!\n";
            cout << "Berhasil kabur ke tempat aman.\n";
            return; 
        }

        if (m.hp > 0) {
            int dmg = max(5, m.atk - p.armVal); 
            p.hp -= dmg;
            cout << m.name << " menyerang " << dmg << " dmg!\n";
        }
    }

    if (p.hp > 0) {
        cout << "\nMENANG! +" << m.gold << " Gold.\n";
        p.gold += m.gold;
        if (c == 5) {
            for (int i=13; i<29; i++){
                slow_print(semuacerita[i],50);
            }
            slow_print("\n\n!!! TAMAT !!!\nKamu membuktikan diri sebagai Guardian Terminalia!\n",50);
            slow_print("Made By :\nDUNGA AKBAR MURSYIDI\nMUHAMMAD ROSYIID KHOIRUDIN\nNABILLA AISYAH PUTRI\nRAFIE ALFARROSI FIKRI\n",75);
            cout << "";
            exit(0);
        }
    } else {
        cout << "\nKamu pingsan dan diseret ke desa.\n";
        p.hp = 1;
    }
}

void train (Player& p){
    cout<< semuacerita[12];
    battle(p, 0);
}

void shop(Player& p) {
    bool shopping = true;
    
    while(shopping) {
        cout << "\n====================== TOKO ASKARI =======================\n";
        cout << semuacerita[10] << endl;
        cout << "Uangmu: " << p.gold << " G | HP: " << p.hp << "\n";
        cout << "------------------------------------------------------------\n";
        cout << left << setw(4) << "No" << setw(37) << "Nama Barang" << setw(10) << "Efek" << "Harga\n";
        cout << "------------------------------------------------------------\n";

        for (int i = 0; i < 18; i++) {
            string statType = "";
            if (i <= 9) statType = "Atk";
            else if (i <= 14) statType = "Def";
            else statType = "Heal";

            cout << left << setw(4) << (i + 1) 
                 << setw(37) << items[i].name 
                 << "+" << setw(1) << items[i].value << setw(8) <<statType 
                 << items[i].price << " G" << endl;
        }
        cout << "0.   Keluar\n";
        cout << "-----------------------------------------------------------\n";
        cout << semuacerita[11];
        
        int choice;
        cin >> choice;

        if (choice == 0) {
            shopping = false;
            cout << semuacerita[11];
        } 
        else if (choice > 0 && choice <= 18) {
            int idx = choice - 1; 

            if (p.gold >= items[idx].price) {
                p.gold -= items[idx].price; 
                
                // Barang 0-9 SENJATA
                if (idx <= 9) {
                    p.wpnName = items[idx].name;
                    p.wpnVal = items[idx].value;
                    cout << ">> Kamu melengkapi " << items[idx].name << "! (Atk +" << items[idx].value << ")\n";
                }
                // Barang 10-14 ARMOR
                else if (idx <= 14) {
                    p.armName = items[idx].name;
                    p.armVal = items[idx].value;
                    cout << ">> Kamu mengenakan " << items[idx].name << "! (Def +" << items[idx].value << ")\n";
                }
                // Barang 15-17 POTION
                else if (idx == 15 && idx == 17){
                    p.hp += items[idx].value;
                    cout << ">> Gluk gluk... HP bertambah " << items[idx].value << "!\n";
                } else {
                    p.potions ++;
                    cout << ">> +1 potion!\n";
                }
            } else {
                cout << ">> Uang tidak cukup, Nak!\n";
            }
        } else {
            cout << ">> Barang tidak ada di daftar.\n";
        }
        if(shopping) {
            cout << "\n(Tekan Enter untuk lanjut belanja...)";
            cin.ignore(); cin.get();
        }
    }
}

void exploreAbyss(Player& p, int depth) {
    if (p.hp <= 0) {
        cout << "\n>> Kamu pingsan di kedalaman " << depth << "...\n";
        return;
    }

    cout << "\n\n[" << string(depth, '>') << " ABYSS LANTAI " << depth << "]\n";
    cout << "Suasana semakin gelap... (HP: " << p.hp << ")\n";

    int luck = rand() % 100;

    if (luck < 70) { 
        cout << "!! Monster muncul dari kegelapan !!\n";
        int enemyHp = 50 * depth;
        int enemyAtk = 5 * depth;
        
        while(enemyHp > 0 && p.hp > 0) {
            int dmg = 10 + p.wpnVal + (rand()%10);
            enemyHp -= dmg;
            cout << "Hit musuh " << dmg << " dmg. ";
            
            if(enemyHp > 0) {
                int monsterDmg = max(1, enemyAtk - p.armVal);
                p.hp -= monsterDmg;
                cout << "Kamu kena " << monsterDmg << " dmg!\n";
            }
        }

        if (p.hp <= 0) {
            cout << ">> Kamu GUGUR di lantai " << depth << ".\n";
            p.hp = 1; 
            return;
        } else {
            cout << ">> Monster kalah! Dapat " << (20 * depth) << " Gold.\n";
            p.gold += (20 * depth);
        }
    } else {
        cout << "$$ Beruntung! Kamu menemukan peti harta karun! $$\n";
        p.gold += (50 * depth);
        cout << "Dapat " << (50 * depth) << " Gold!\n";
    }
    
    cout << "\nLanjut ke lantai lebih dalam (" << (depth + 1) << ")? (y/n) > ";
    char choice; cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        exploreAbyss(p, depth + 1); 
    } else {
        cout << "Kamu memutuskan kembali ke permukaan membawa hasil jarahan.\n";
    }
}

void saveGame(Player& p) {
    ofstream f("save_story.txt");
    if (f.is_open()) {
        f << p.name << "\n" << p.hp << "\n" << p.maxHp << "\n" << p.xp << "\n" << p.gold << "\n" << p.potions << "\n" 
          << p.wpnName << "\n" << p.wpnVal << "\n" << p.armName << "\n" << p.armVal;
        cout << "Tersimpan.\n";
    }
}

bool loadGame(Player& p) {
    ifstream f("save_story.txt");
    if (f.is_open()) {
        getline(f, p.name);
        f >> p.hp >> p.maxHp >> p.xp >> p.gold >> p.potions; f.ignore();
        getline(f, p.wpnName); f >> p.wpnVal; f.ignore();
        getline(f, p.armName); f >> p.armVal;
        return true;
    }
    return false;
}

int loadall(string semuacerita[], const string& savefile, string battle[], const string& battletex) {
    ifstream fin(savefile);
    if (!fin.is_open()) {
        cout << "Gagal membuka file Story (" << savefile << ")!\n";
        return 0;
    }
    
    int count = 0;
    while (count < 100) { 
        if (!getline(fin, semuacerita[count])) break;
        count++;
    }
    fin.close(); 

    ifstream loadin(battletex);
    if (!loadin.is_open()) {
        cout << "Gagal membuka file Battle (" << battletex << ")!\n";
        return 0;
    }   
    
    count = 0;
    while (count < 100) {
        if (!getline(loadin, battle[count])) break;
        count++;
    }
    loadin.close(); 
    
    int x = 32;
    bosses[0].desc =  semuacerita[12];
    for (int i = 1; i <= 5; i++){
        if (x < 100) {
            bosses[i].desc = semuacerita[x];
        }
        x += 2;
    }
    return count;
}


int main() {
    srand(time(0));
    Player p;
    cout << setw(70);
    slow_print("GUARDIAN TERMINALIA\n", 50);
    
	int loadedCount = loadall(semuacerita, "Story Board1.txt", battletext, "BattleText.txt"); 
    cout << "==================================\n";
    cout << "1. New Game\n";
    cout << "2. Continue\n ";
    cout << "==================================\n> ";
    int start; cin >> start;
    if (start == 2 && loadGame(p)) cout << "Welcome back " << p.name << "!\n";
    else {
        cout << "Nama Pahlawan: "; cin.ignore(); getline(cin, p.name);
        showIntro(p.name);
    }

    while (true) {
        p.stats();
        cout << "1. Adventure (Pilih Boss)\n2. Shop\n3. Tidur \n4. Train \n5. Survival Abyss \n6. Exit\n> ";
        char c; cin >> c;
        if (c == '1') battle(p, 1);
        else if (c == '2') shop(p);
        else if (c == '3') sleep(p); 
        else if (c == '4') train(p);
        else if (c == '5') exploreAbyss(p,1);
        else if (c == '6') {
			cout<<"Save game? (y/n) : ";
			char j;
			cin>>j;
			if(j=='y') {
			 saveGame(p); break;} 
			if(j=='n') break;}
        else cout << "\nPilihan tidak Valid!\n";
    }
    return 0;
}
