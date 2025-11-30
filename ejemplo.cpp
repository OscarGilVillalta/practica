#include <iostream>
#include <set>
#include <unordered_map>
#include <map>
#include <vector>
#include <algorithm>

struct Player
{
    int id;
    std::string name;
    int level;
    std::string type_class;
    int power;

    bool operator<(const Player &other) const
    {
        return id < other.id;
    }
};

void add_players(std::set<Player> &p, std::map<std::string, std::set<int>> &c_p, std::unordered_map<int, Player> &d_p_a, std::vector<int> &l);
bool search_level(std::vector<int> &l, int level);
void acces_data(std::unordered_map<int, Player> &d_p_a, int &search_ID);
void print_filter_level(std::set<Player> &p, int &min_power);
void top_levels(std::set<Player> &p);

int main()
{
    std::set<Player> players;
    std::map<std::string, std::set<int>> class_players;
    std::unordered_map<int, Player> data_player_acces;
    std::vector<int> levels;
    int opc = 0;

    do
    {
        std::cout << "|----MENU----|\n"
                  << "[1] Add a player\n"
                  << "[2] Search by level\n"
                  << "[3] Data player by ID\n"
                  << "[4] Filter by player power\n"
                  << "[5] Top 3 of players\n"
                  << "[6] Exit\n";
        std::cin >> opc;
        switch (opc)
        {
        case 1:
            add_players(players, class_players, data_player_acces, levels);
            break;
        case 2:
        {
            int level = 0;
            std::cout << "level: ";
            std::cin >> level;
            if (search_level(levels, level))
                std::cout << "The level: " << level << " exist!\n";
            else
                std::cout << "The level: " << level << " doesn't exist...\n";
            break;
        }
        case 3:
        {
            int search_ID;
            std::cout << "ID: ";
            std::cin >> search_ID;
            acces_data(data_player_acces, search_ID);
            break;
        }
        case 4:
        {
            int min_power;
            std::cout << "minimun power: ";
            std::cin >> min_power;
            print_filter_level(players, min_power);
            break;
        }
        case 5:
            top_levels(players);
            break;
        case 6:
            std::cout << "Exit...";
            break;
        default:
            std::cout << "Invalid option!";
            break;
        }
    } while (opc != 6);

    return 0;
}

void add_players(std::set<Player> &p, std::map<std::string, std::set<int>> &c_p, std::unordered_map<int, Player> &d_p_a, std::vector<int> &l)
{
    Player new_player;

    std::cout << "Introduce your ID: ";
    std::cin >> new_player.id;
    std::cout << "Introduce your name: ";
    std::getline(std::cin >> std::ws, new_player.name);
    std::cout << "Introduce your level: ";
    std::cin >> new_player.level;
    std::cout << "Introduce your class: ";
    std::getline(std::cin >> std::ws, new_player.type_class);
    std::cout << "Introduce your power: ";
    std::cin >> new_player.power;

    p.insert(new_player);                             // Add a new player
    c_p[new_player.type_class].insert(new_player.id); // Class player list
    d_p_a[new_player.id] = new_player;                // ID list player
    l.push_back(new_player.level);                    // Level sort
    std::sort(l.begin(), l.end());

    return;
}

bool search_level(std::vector<int> &l, int level)
{
    if (l.empty())
    {
        std::cout << "There are no existing players\n";
        return 0;
    }
    auto it = std::binary_search(l.begin(), l.end(), level);

    return it;
}

void acces_data(std::unordered_map<int, Player> &d_p_a, int &search_ID)
{
    if (d_p_a.empty())
    {
        std::cout << "There are no existing players\n";
        return;
    }

    auto it = d_p_a.find(search_ID);

    if (it != d_p_a.end())
    {
        std::cout << "|-----DATA PLAYER-----|\n"
                  << "ID: " << it->first << "\n"
                  << "name: " << it->second.name << "\n"
                  << "level: " << it->second.level << "\n"
                  << "class: " << it->second.type_class << "\n"
                  << "power: " << it->second.power << "\n";
    }
    else
        std::cout << "The ID doesn't exist\n";
}

void print_filter_level(std::set<Player> &p, int &min_power)
{
    if (p.empty())
    {
        std::cout << "There are no existing players\n";
        return;
    }

    std::cout << "Players with a more power than " << min_power << ": \n";
    for (auto &c : p)
    {
        if (c.power > min_power)
        {
            std::cout << c.name << " : " << c.power << "\n";
        }
    }
}

void top_levels(std::set<Player> &p)
{
    if (p.empty())
    {
        std::cout << "There are no existing players\n";
        return;
    }

    std::vector<Player> temp(p.begin(), p.end());

    std::sort(temp.begin(), temp.end(), [&](const Player &a, const Player &b)
              { return a.power > b.power; });

    for (int i = 0; i < temp.size() && i < 3; ++i)
    {
        std::cout << "[" << i + 1 << "] " << temp.at(i).name << " : " << temp.at(i).power << "\n";
    }
}
