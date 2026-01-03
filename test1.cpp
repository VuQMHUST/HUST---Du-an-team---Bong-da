#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <fstream>
using namespace std;

class Team {
private:
    string name;
    int won, drawn, lost, goalFor, goalAgainst, played;
public:
    Team(string n, int w, int d, int l, int gf, int ga)
        : name(n), won(w), drawn(d), lost(l), goalFor(gf), goalAgainst(ga) {
        played = w + d + l;
    };

    int getPoints() const {
        return 3 * won + drawn;
    }
    string getName() const {return name;};
    int getPlayed() const {return played;};
    int getWon() const {return won;};
    int getDrawn() const {return drawn;};
    int getLost() const {return lost;};
    int getGoalFor() const {return goalFor;};
    int getGoalAgainst() const {return goalAgainst;};
    int getGoalDifference() const {return goalFor - goalAgainst ;};

    ~Team() = default;
};

class League {
private:
    string titleLeague;
    vector<Team> TeamsOfLeague;
public:
    League(string n, vector<Team> t)
        :titleLeague(n), TeamsOfLeague(t) {};
    void searchByName(string fname) {
        bool exist = false;
        for (const Team& t : TeamsOfLeague) {
            if (t.getName() == fname) {
                exist = true;
                cout << "Doi bong: " << t.getName() << endl
                     << "So tran da thi dau: " << t.getPlayed() << endl
                     << "T - H - B: " << t.getWon() << " - " << t.getDrawn() << " - " << t.getLost() << endl
                     << "So ban thang: " << t.getGoalFor() << endl
                     << "So ban thua: " << t.getGoalAgainst() << endl
                     << "Hieu so: " << t.getGoalDifference() << endl
                     << "Diem: " << t.getPoints() << endl;
            }
        }
        if (!exist) cout << "Not founded";
    }

    void printRank() {
        sort(TeamsOfLeague.begin(), TeamsOfLeague.end(), [](const Team& a, const Team& b) {
            if (a.getPoints() != b.getPoints())
                return a.getPoints() > b.getPoints();
            return a.getGoalDifference() > b.getGoalDifference();
        });
        int rank = 1;
        cout << "BXH " << titleLeague << ": " << endl;
        cout << left << setw(6) << "Rank"
             << left << setw(20) << "Team"
             << left << setw(6) << "Tr"
             << left << setw(6) << "T"
             << left << setw(6) << "H"
             << left << setw(6) << "B"
             << left << setw(6) << "BT"
             << left << setw(6) << "BB"
             << left << setw(6) << "HS"
             << left << setw(6) << "Diem" << endl;
        cout << string(73, '-') << endl;
        for (const Team& t : TeamsOfLeague) {
            cout << left << setw(6) << rank++
                 << left << setw(20) << t.getName()
                 << left << setw(6) << t.getPlayed()
                 << left << setw(6) << t.getWon()
                 << left << setw(6) << t.getDrawn()
                 << left << setw(6) << t.getLost()
                 << left << setw(6) << t.getGoalFor()
                 << left << setw(6) << t.getGoalAgainst()
                 << left << setw(6) << t.getGoalDifference()
                 << left << setw(6) << t.getPoints() << endl;
        }
    }
};

vector<Team> inputTeam() {
    vector<Team> listTeam;
    string nameFile;
    cout << "Vui long cung cap file giai dau cua ban: ";
    cin >> nameFile;
    int numOfTeams, w, d, l, gf, ga;
    string n;
    fstream file;
    file.open(nameFile, ios::in);
    if (!file.is_open()) {
        cout << "Khong the mo file nay! ";
        return listTeam;
    }
    while (getline(file, n)) {
        file >> w >> d >> l >> gf >> ga;
        file.ignore();
        listTeam.push_back( Team(n, w, d, l, gf, ga) );
    }
    file.close();
    return listTeam;
}

void mainLoop(League &leaguef) {
    int choice;
    do {
        system("cls");
        cout << "=== LeagueStatics ===" << endl
             << "0. Thoat." << endl
             << "1. Tra cuu Bang Xep Hang." << endl
             << "2. Tim Kiem Thong Tin Bang Ten Doi Bong." << endl
             << "Nhap lua chon: ";
        cin >> choice;
        string nameTeam;
        switch (choice) {
            case 0:
                break;
            case 1:
                leaguef.printRank();
                break;
            case 2:
                cout << "Nhap ten doi bong: ";
                cin.ignore();
                getline(cin, nameTeam);
                leaguef.searchByName(nameTeam);
                break;
            default:
                cout << "Lua chon khong hop le.";
        };
        if (choice != 0) {
            cout << endl << "Nhap phim bat ki de tiep tuc...";
            cin.ignore();
            cin.get();
            ;
        }
    } while (choice != 0);
}

int main() {
    string league = "England Premier League 2024/2025";
    League EPL(league, inputTeam());
    mainLoop(EPL);
}