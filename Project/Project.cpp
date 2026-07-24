/*
╔═══════════════════════════════════════════════════════════════════════════╗
║                     DEFAULT CREDENTIALS                                   ║
╚═══════════════════════════════════════════════════════════════════════════╝

ADMIN:
  Username: admin
  Password: admin123

STAFF:
  Username: john    | Password: staff123
  Username: sarah   | Password: staff456
  Username: mike    | Password: staff789

MEMBERS:
  ID: 10001 | PIN: 1234 | Alice Cooper    | VIP
  ID: 10002 | PIN: 5678 | Bob Wilson      | Platinum
  ID: 10003 | PIN: 9012 | Charlie Brown   | Gold
  ID: 10004 | PIN: 3456 | Diana Prince    | Silver
*/



#include "json.hpp"
using json = nlohmann::json;

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include <cmath>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;



// ═══════════════════════════════════════════════════════════════════════════
// UTILITY FUNCTIONS
// ═══════════════════════════════════════════════════════════════════════════

void pause() {
    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║  Press ENTER to continue...                                    ║\n";
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
    cin.ignore();
    cin.get();
}

void printBanner(const string& text) {
    int width = 70;
    cout << "\n╔";
    for (int i = 0; i < width; i++) cout << "═";
    cout << "╗\n";

    int padding = (width - text.length()) / 2;
    cout << "║";
    for (int i = 0; i < padding; i++) cout << " ";
    cout << text;
    for (int i = 0; i < width - padding - text.length(); i++) cout << " ";
    cout << "║\n";

    cout << "╚";
    for (int i = 0; i < width; i++) cout << "═";
    cout << "╝\n";
}

void printSection(const string& text) {
    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
    cout << "│ " << left << setw(62) << text << " │\n";
    cout << "└────────────────────────────────────────────────────────────────┘\n";
}

void printError(const string& msg) {
    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║  ✗ ERROR: " << left << setw(52) << msg << " ║\n";
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
}

void printSuccess(const string& msg) {
    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║  ✓ SUCCESS: " << left << setw(50) << msg << " ║\n";
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
}

void printWarning(const string& msg) {
    cout << "\n╔═════════════════════════════════════════════════════════════════╗\n";
    cout << "║  ⚠ WARNING: " << left << setw(50) << msg << " ║\n";
    cout << "╚═════════════════════════════════════════════════════════════════╝\n";
}

bool validateInput(int min, int max, int& input) {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        printError("Invalid input! Please enter a number.");
        return false;
    }
    if (input < min || input > max) {
        printError("Input out of range!");
        return false;
    }
    return true;
}

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

template<typename T>
void displayPaginatedList(const vector<T*>& items, 
                          void (*displayFunc)(const T*),
                          const string& listTitle,
                          int itemsPerPage = 5) {
    if (items.empty()) {
        printWarning("No items to display.");
        return;
    }

    int totalPages = (items.size() + itemsPerPage - 1) / itemsPerPage;
    int currentPage = 1;

    while (true) {
         
        printSection(listTitle);

        int startIdx = (currentPage - 1) * itemsPerPage;
        int endIdx = min(startIdx + itemsPerPage, (int)items.size());

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  Page " << currentPage << " of " << totalPages 
             << " | Showing " << startIdx + 1 << "-" << endIdx 
             << " of " << items.size() << string(32, ' ') << "│\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n\n";

        for (int i = startIdx; i < endIdx; i++) {
            displayFunc(items[i]);
        }

        cout << "\n\n";
        if (currentPage > 1) cout << "   [P] Previous Page";
        if (currentPage < totalPages) cout << "   [N] Next Page";
        cout << "   [Q] Quit";
        cout << "\n\n";
        cout << "\n  Enter choice: ";

        string choice;
        cin >> choice;
        
        if (choice == "N" || choice == "n") {
            if (currentPage < totalPages) currentPage++;
        } else if (choice == "P" || choice == "p") {
            if (currentPage > 1) currentPage--;
        } else if (choice == "Q" || choice == "q") {
            break;
        }
    }
}


// ═══════════════════════════════════════════════════════════════════════════
// DATE CLASS
// ═══════════════════════════════════════════════════════════════════════════

class Date {

    public:

    int day, month, year;

    Date() : day(1), month(1), year(2025) {}
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    bool isExpired() const {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        if (year < 1900 + ltm->tm_year) return true;
        if (year > 1900 + ltm->tm_year) return false;
        if (month < 1 + ltm->tm_mon) return true;
        if (month > 1 + ltm->tm_mon) return false;
        return day < ltm->tm_mday;
    }

    string toString() const {
        ostringstream oss;
        oss << setfill('0') << setw(2) << day << "/"
            << setw(2) << month << "/" << year;
        return oss.str();
    }

    json toJSON() const {
        return json{
            {"day", day},
            {"month", month},
            {"year", year}
        };
    }

    static Date fromString(const string& str) {
        Date d;
        sscanf(str.c_str(), "%d/%d/%d", &d.day, &d.month, &d.year);
        return d;
    }

    static Date fromJSON(const json& j) {
        return Date(j["day"], j["month"], j["year"]);
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// PAYMENT CLASS
// ═══════════════════════════════════════════════════════════════════════════

class Payment {

    public:

    string method;
    float amount;
    bool completed;
    string transactionID;

    Payment() : amount(0.0f), completed(false) {}

    Payment(string m, float a) : method(m), amount(a), completed(false) {
        transactionID = "TXN" + to_string(rand() % 100000);
    }

    bool process() {
        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│                     PAYMENT PROCESSING                         │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Method:         " << left << setw(46) << method << "│\n";
        cout << "│  Amount:         $" << left << setw(45) << fixed << setprecision(2) << amount << "│\n";
        cout << "│  Transaction ID: " << left << setw(46) << transactionID << "│\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n\n";

        if (method == "Cash") {
            float paid;
            cout << "  Enter amount paid: $";
            cin >> paid;
            if (paid >= amount) {
                cout << "\n  Change: $" << fixed << setprecision(2) << (paid - amount) << "\n";
                completed = true;
            } else {
                printError("Insufficient amount!");
                return false;
            }
        } else if (method == "Card") {
            string cardNum;
            cout << "  Enter card number (16 digits): ";
            cin >> cardNum;
            if (cardNum.length() == 16) {
                completed = true;
            } else {
                printError("Invalid card number!");
                return false;
            }
        } else if (method == "Wallet") {
            string walletID;
            cout << "  Enter wallet ID: ";
            cin >> walletID;
            if (!walletID.empty()) {
                completed = true;
            } else {
                printError("Invalid wallet ID!");
                return false;
            }
        }

        if (completed) {
            printSuccess("Payment successful!");
        }
        return completed;
    }

    json toJSON() const {
        return json{
            {"method", method},
            {"amount", amount},
            {"completed", completed},
            {"transactionID", transactionID}
        };
    }

    static Payment fromJSON(const json& j) {
        Payment p;
        p.method = j["method"];
        p.amount = j["amount"];
        p.completed = j["completed"];
        p.transactionID = j["transactionID"];
        return p;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// DYNAMIC PRICING ENGINE
// ═══════════════════════════════════════════════════════════════════════════

int extractHourFromShowtime(const string& showtime) {
    try {
        size_t colonPos = showtime.find(':');
        if (colonPos != string::npos) {
            return stoi(showtime.substr(0, colonPos));
        }
    } catch (...) {
        return 12;
    }
    return 12;
}

bool isWeekend() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    int dayOfWeek = ltm->tm_wday;
    return (dayOfWeek == 0 || dayOfWeek == 6);
}

float calculateDynamicPrice(float basePrice, const string& showtime, 
                           int bookingCount, int seatRow, int seatCol,
                           float memberDiscount = 0.0f) {
    float finalPrice = basePrice;

    int hour = extractHourFromShowtime(showtime);
    float timeFactor = 1.0f;
    if (hour >= 18 && hour <= 22) {
        timeFactor = 1.15f;
    } else if (hour >= 10 && hour <= 14) {
        timeFactor = 0.95f;
    }

    float weekendFactor = isWeekend() ? 1.10f : 1.0f;

    float demandFactor = 1.0f;
    if (bookingCount > 50) {
        demandFactor = 1.20f;
    } else if (bookingCount > 30) {
        demandFactor = 1.10f;
    } else if (bookingCount > 15) {
        demandFactor = 1.05f;
    }

    float seatFactor = 1.0f;
    bool isCenterCol = (seatCol >= 4 && seatCol <= 6);
    bool isMiddleRow = (seatRow >= 3 && seatRow <= 4);
    
    if (isCenterCol && isMiddleRow) {
        seatFactor = 1.10f;
    } else if (isCenterCol || isMiddleRow) {
        seatFactor = 1.05f;
    } else if (seatRow <= 1) {
        seatFactor = 0.90f;
    }

    finalPrice = basePrice * timeFactor * weekendFactor * demandFactor * seatFactor;

    finalPrice *= (1.0f - memberDiscount);

    finalPrice = round(finalPrice * 100) / 100;
    
    return finalPrice;
}

void displayPricingBreakdown(float basePrice, const string& showtime, 
                            int bookingCount, int seatRow, int seatCol,
                            float memberDiscount = 0.0f) {
    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
    cout << "│  DYNAMIC PRICING BREAKDOWN                                     │\n";
    cout << "├────────────────────────────────────────────────────────────────┤\n";
    cout << "│  Base Price:      $" << left << setw(44) << fixed << setprecision(2) << basePrice << "│\n";
    
    int hour = extractHourFromShowtime(showtime);
    string timeDesc = "Standard";
    if (hour >= 18 && hour <= 22) timeDesc = "Peak Evening (+15%)";
    else if (hour >= 10 && hour <= 14) timeDesc = "Matinee (-5%)";
    cout << "│  Time Factor:     " << left << setw(45) << timeDesc << "│\n";
    
    if (isWeekend()) {
        cout << "│  Weekend Bonus:   +10%                                          │\n";
    }
    
    string demandDesc = "Normal";
    if (bookingCount > 50) demandDesc = "High Demand (+20%)";
    else if (bookingCount > 30) demandDesc = "Popular (+10%)";
    else if (bookingCount > 15) demandDesc = "Growing (+5%)";
    cout << "│  Demand Factor:   " << left << setw(45) << demandDesc << "│\n";
    
    bool isCenterCol = (seatCol >= 4 && seatCol <= 6);
    bool isMiddleRow = (seatRow >= 3 && seatRow <= 4);
    string seatDesc = "Standard";
    if (isCenterCol && isMiddleRow) seatDesc = "Premium Center (+10%)";
    else if (isCenterCol || isMiddleRow) seatDesc = "Good Location (+5%)";
    else if (seatRow <= 1) seatDesc = "Front Row (-10%)";
    cout << "│  Seat Location:   " << left << setw(45) << seatDesc << "│\n";
    
    if (memberDiscount > 0) {
        cout << "│  Member Discount: -" << (int)(memberDiscount * 100) << "%"
             << string(40, ' ') << "│\n";
    }
    
    float finalPrice = calculateDynamicPrice(basePrice, showtime, bookingCount, 
                                            seatRow, seatCol, memberDiscount);
    cout << "├────────────────────────────────────────────────────────────────┤\n";
    cout << "│  FINAL PRICE:     $" << left << setw(42) << finalPrice << "  │\n";
    cout << "└────────────────────────────────────────────────────────────────┘\n";
}


// ═══════════════════════════════════════════════════════════════════════════
// MOVIE & AVL TREE
// ═══════════════════════════════════════════════════════════════════════════

class Movie {

    public:

    int movieID;
    string title, genre;
    int duration, rating, bookingCount;
    float basePrice;
    vector<string> showtimes;

    Movie() : movieID(0), duration(0), rating(0), bookingCount(0) {}

    Movie(int i, string t, string g, int d, float r, float p = 10.0f)
        : movieID(i), title(t), genre(g), duration(d), rating(r), basePrice(p), bookingCount(0) {}

    void addShowtime(const string& time) {
        showtimes.push_back(time);
    }

    json toJSON() const {
        return json{
            {"movieID", movieID},
            {"title", title},
            {"genre", genre},
            {"duration", duration},
            {"rating", rating},
            {"basePrice", basePrice},
            {"bookingCount", bookingCount},
            {"showtimes", showtimes}
        };
    }

    static Movie fromJSON(const json& j) {
        Movie m(j["movieID"], j["title"], j["genre"],
                j["duration"], j["rating"], j.value("basePrice", 10.0f));
        m.bookingCount = j.value("bookingCount", 0);
        if (j.contains("showtimes")) {
            m.showtimes = j["showtimes"].get<vector<string>>();
        }
        return m;
    }

    void display() const {
        cout << "┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  Movie ID:    " << left << setw(49) << movieID << "│\n";
        cout << "│  Title:       " << left << setw(49) << title << "│\n";
        cout << "│  Genre:       " << left << setw(49) << genre << "│\n";
        cout << "│  Duration:    " << left << setw(49) << (to_string(duration) + " minutes") << "│\n";
        cout << "│  Rating:      " << left << setw(49) << (to_string(rating) + "/10") << "│\n";
        cout << "│  Base Price:  $" << left << setw(48) << fixed << setprecision(2) << basePrice << "│\n";
        cout << "│  Bookings:    " << left << setw(49) << bookingCount << "│\n";
        cout << "│  Showtimes:   ";
        if (!showtimes.empty()) {
            cout << left << setw(49) << showtimes[0] << "│\n";
            for (size_t i = 1; i < showtimes.size(); i++) {
                cout << "│               " << left << setw(49) << showtimes[i] << "│\n";
            }
        } else {
            cout << left << setw(49) << "None" << "│\n";
        }
        cout << "└────────────────────────────────────────────────────────────────┘\n";
    }
};

struct AVLNode {

    Movie movie;
    int height;
    AVLNode *left, *right;

    AVLNode(Movie m) : movie(m), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {

    private:

    AVLNode* root;
    int totalMovies;

    int getHeight(AVLNode* n) { return n ? n->height : 0; }
    int getBalance(AVLNode* n) { return n ? getHeight(n->left) - getHeight(n->right) : 0; }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        return y;
    }

    AVLNode* insert(AVLNode* node, Movie m) {
        if (!node) return new AVLNode(m);

        if (m.movieID < node->movie.movieID) node->left = insert(node->left, m);
        else if (m.movieID > node->movie.movieID) node->right = insert(node->right, m);
        else return node;

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int bal = getBalance(node);

        if (bal > 1 && m.movieID < node->left->movie.movieID) return rightRotate(node);
        if (bal < -1 && m.movieID > node->right->movie.movieID) return leftRotate(node);
        if (bal > 1 && m.movieID > node->left->movie.movieID) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (bal < -1 && m.movieID < node->right->movie.movieID) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    AVLNode* minNode(AVLNode* n) {
        while (n->left) n = n->left;
        return n;
    }

    AVLNode* deleteNode(AVLNode* root, int id) {
        if (!root) return root;

        if (id < root->movie.movieID) root->left = deleteNode(root->left, id);
        else if (id > root->movie.movieID) root->right = deleteNode(root->right, id);
        else {
            if (!root->left || !root->right) {
                AVLNode* temp = root->left ? root->left : root->right;
                if (!temp) {
                    temp = root;
                    root = nullptr;
                } else {
                    *root = *temp;
                }
                delete temp;
            } else {
                AVLNode* temp = minNode(root->right);
                root->movie = temp->movie;
                root->right = deleteNode(root->right, temp->movie.movieID);
            }
        }

        if (!root) return root;

        root->height = 1 + max(getHeight(root->left), getHeight(root->right));
        int bal = getBalance(root);

        if (bal > 1 && getBalance(root->left) >= 0) return rightRotate(root);
        if (bal > 1 && getBalance(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }
        if (bal < -1 && getBalance(root->right) <= 0) return leftRotate(root);
        if (bal < -1 && getBalance(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }
        return root;
    }

    void collectMovies(AVLNode* n, vector<Movie*>& movies) {
        if (n) {
            collectMovies(n->left, movies);
            movies.push_back(&n->movie);
            collectMovies(n->right, movies);
        }
    }

    void inorder(AVLNode* n) {
        if (n) {
            inorder(n->left);
            n->movie.display();
            inorder(n->right);
        }
    }

    AVLNode* search(AVLNode* n, int id) {
        if (!n || n->movie.movieID == id) return n;
        return (id < n->movie.movieID) ? search(n->left, id) : search(n->right, id);
    }

    void findMostBooked(AVLNode* n, Movie*& m) {
        if (n) {
            findMostBooked(n->left, m);
            if (!m || n->movie.bookingCount > m->bookingCount) m = &n->movie;
            findMostBooked(n->right, m);
        }
    }

    void findHighestRated(AVLNode* n, Movie*& m) {
        if (n) {
            findHighestRated(n->left, m);
            if (!m || n->movie.rating > m->rating) m = &n->movie;
            findHighestRated(n->right, m);
        }
    }

    public:

    AVLTree() : root(nullptr), totalMovies(0) {}

    void addMovie(Movie m) {
        root = insert(root, m);
        totalMovies++;
    }

    void removeMovie(int id) {
        root = deleteNode(root, id);
        totalMovies--;
    }

    void displayAll() {
        if (!root) {
            printWarning("No movies available.");
            return;
        }
        printSection("ALL MOVIES");
        inorder(root);
    }

    Movie* searchMovie(int id) {
        AVLNode* n = search(root, id);
        return n ? &n->movie : nullptr;
    }

    void incBooking(int id) {
        Movie* m = searchMovie(id);
        if (m) m->bookingCount++;
    }

    void decBooking(int id) {
        Movie* m = searchMovie(id);
        if (m && m->bookingCount > 0) m->bookingCount--;
    }

    Movie* getMostBooked() {
        Movie* m = nullptr;
        findMostBooked(root, m);
        return m;
    }

    Movie* getHighestRated() {
        Movie* m = nullptr;
        findHighestRated(root, m);
        return m;
    }

    int getCount() const { return totalMovies; }

    vector<Movie*> getAllMovies() {
        vector<Movie*> movies;
        collectMovies(root, movies);
        return movies;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// MEMBER & HASH TABLE
// ═══════════════════════════════════════════════════════════════════════════

class Member {

    public:

    int memberID, bookingHistory;
    string name, pin, type;
    Date expiry;
    float discount;

    Member() : memberID(0), bookingHistory(0), discount(0.0f) {}

    Member(int id, string n, string p, string t, Date e)
        : memberID(id), name(n), pin(p), type(t), expiry(e), bookingHistory(0) {
        if (t == "VIP") discount = 0.25f;
        else if (t == "Platinum") discount = 0.20f;
        else if (t == "Gold") discount = 0.15f;
        else discount = 0.10f;
    }

    json toJSON() const {
        return json{
            {"memberID", memberID},
            {"name", name},
            {"pin", pin},
            {"type", type},
            {"expiry", expiry.toJSON()},
            {"bookingHistory", bookingHistory},
            {"discount", discount}
        };
    }

    static Member fromJSON(const json& j) {
        Member m(j["memberID"], j["name"], j["pin"], j["type"],
                Date::fromJSON(j["expiry"]));
        m.bookingHistory = j["bookingHistory"];
        m.discount = j["discount"];
        return m;
    }

    void display() const {
        cout << "┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  Member ID:      " << left << setw(46) << memberID << "│\n";
        cout << "│  Name:           " << left << setw(46) << name << "│\n";
        cout << "│  Type:           " << left << setw(46) << type << "│\n";
        cout << "│  Expiry:         " << left << setw(46) << expiry.toString() << "│\n";
        cout << "│  Discount:       " << left << setw(46) << (to_string((int)(discount * 100)) + "%") << "│\n";
        cout << "│  Total Bookings: " << left << setw(46) << bookingHistory << "│\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";
    }
};

struct HashNode {

    Member member;
    bool occupied, deleted;

    HashNode() : occupied(false), deleted(false) {}
};

class HashTable {

    private:

    static const int SIZE = 100;
    HashNode table[SIZE];
    int count;

    int hash(int k) { return k % SIZE; }
    int probe(int idx, int i) { return (idx + i * i) % SIZE; }

    public:

    HashTable() : count(0) {}

    void insert(Member m) {
        int idx = hash(m.memberID), i = 0;
        while (table[probe(idx, i)].occupied && !table[probe(idx, i)].deleted && i < SIZE) i++;
        if (i < SIZE) {
            int pos = probe(idx, i);
            table[pos].member = m;
            table[pos].occupied = true;
            table[pos].deleted = false;
            count++;
        }
    }

    Member* search(int id) {
        int idx = hash(id), i = 0;
        while (i < SIZE) {
            int pos = probe(idx, i);
            if (!table[pos].occupied && !table[pos].deleted) break;
            if (table[pos].occupied && !table[pos].deleted && table[pos].member.memberID == id)
                return &table[pos].member;
            i++;
        }
        return nullptr;
    }

    bool remove(int id) {
        int idx = hash(id), i = 0;
        while (i < SIZE) {
            int pos = probe(idx, i);
            if (!table[pos].occupied && !table[pos].deleted) break;
            if (table[pos].occupied && !table[pos].deleted && table[pos].member.memberID == id) {
                table[pos].deleted = true;
                table[pos].occupied = false;
                count--;
                return true;
            }
            i++;
        }
        return false;
    }

    void displayAll() {
        if (count == 0) {
            printWarning("No members found.");
            return;
        }
        printSection("ALL MEMBERS");
        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied && !table[i].deleted) {
                table[i].member.display();
            }
        }
    }

    int getCount() const { return count; }

    vector<Member*> getAllMembers() {
        vector<Member*> members;
        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied && !table[i].deleted) {
                members.push_back(&table[i].member);
            }
        }
        return members;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// STAFF & HASH TABLE
// ═══════════════════════════════════════════════════════════════════════════

class Staff {

    public:

    int staffID;
    string username, password, name;
    double salary;

    Staff() : staffID(0), salary(0.0) {}
    Staff(int id, string u, string p, string n, double sal = 3000.0)
        : staffID(id), username(u), password(p), name(n), salary(sal) {}

    json toJSON() const {
        return json{
            {"staffID", staffID},
            {"username", username},
            {"password", password},
            {"name", name},
            {"salary", salary}
        };
    }

    static Staff fromJSON(const json& j) {
        double sal = j.value("salary", 3000.0);
        return Staff(j["staffID"], j["username"], j["password"], j["name"], sal);
    }

    void display() const {
        cout << "┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  Staff ID:  " << left << setw(51) << staffID << "│\n";
        cout << "│  Name:      " << left << setw(51) << name << "│\n";
        cout << "│  Username:  " << left << setw(51) << username << "│\n";
        cout << "│  Salary:    $" << left << setw(50) << fixed << setprecision(2) << salary << "│\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";
    }
};

struct StaffHashNode {

    Staff staff;
    bool occupied, deleted;

    StaffHashNode() : occupied(false), deleted(false) {}
};

class StaffHashTable {

    private:

    static const int SIZE = 50;
    StaffHashNode table[SIZE];
    int count;

    int hash(int k) { return k % SIZE; }
    int probe(int idx, int i) { return (idx + i * i) % SIZE; }

    public:

    StaffHashTable() : count(0) {}

    void insert(Staff s) {
        int idx = hash(s.staffID), i = 0;
        while (table[probe(idx, i)].occupied && !table[probe(idx, i)].deleted && i < SIZE) i++;
        if (i < SIZE) {
            int pos = probe(idx, i);
            table[pos].staff = s;
            table[pos].occupied = true;
            table[pos].deleted = false;
            count++;
        }
    }

    Staff* search(string username, string password) {
        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied && !table[i].deleted) {
                if (table[i].staff.username == username && table[i].staff.password == password) {
                    return &table[i].staff;
                }
            }
        }
        return nullptr;
    }

    Staff* searchByID(int id) {
        int idx = hash(id), i = 0;
        while (i < SIZE) {
            int pos = probe(idx, i);
            if (!table[pos].occupied && !table[pos].deleted) break;
            if (table[pos].occupied && !table[pos].deleted && table[pos].staff.staffID == id)
                return &table[pos].staff;
            i++;
        }
        return nullptr;
    }

    bool remove(int id) {
        int idx = hash(id), i = 0;
        while (i < SIZE) {
            int pos = probe(idx, i);
            if (!table[pos].occupied && !table[pos].deleted) break;
            if (table[pos].occupied && !table[pos].deleted && table[pos].staff.staffID == id) {
                table[pos].deleted = true;
                table[pos].occupied = false;
                count--;
                return true;
            }
            i++;
        }
        return false;
    }

    void displayAll() {
        if (count == 0) {
            printWarning("No staff members found.");
            return;
        }
        printSection("ALL STAFF MEMBERS");
        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied && !table[i].deleted) {
                table[i].staff.display();
            }
        }
    }

    int getCount() const { return count; }

    vector<Staff*> getAllStaff() {
        vector<Staff*> staff;
        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied && !table[i].deleted) {
                staff.push_back(&table[i].staff);
            }
        }
        return staff;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// BOOKING CLASSES
// ═══════════════════════════════════════════════════════════════════════════

class Booking {

    public:

    int bookingID, customerID, movieID, hallNum, seatRow, seatCol;
    string customerName, showtime;
    bool isVIP, cancelled;
    Payment payment;
    time_t bookingTime;

    Booking() : bookingID(0), customerID(0), movieID(0), hallNum(0),
                seatRow(0), seatCol(0), isVIP(false), cancelled(false) {
        bookingTime = time(0);
    }

    Booking(int bid, int cid, string cn, int mid, int h, int r, int c, bool v, string st)
        : bookingID(bid), customerID(cid), customerName(cn), movieID(mid),
          hallNum(h), seatRow(r), seatCol(c), isVIP(v), showtime(st), cancelled(false) {
        bookingTime = time(0);
    }

    void display() const {
        cout << "│  Booking #" << left << setw(53) << bookingID << "│\n";
        cout << "│    Status:    " << left << setw(49) << (cancelled ? " CANCELLED" : " Active") << "│\n";
        cout << "│    Customer:  " << left << setw(49) << customerName << "│\n";
        cout << "│    Movie ID:  " << left << setw(49) << movieID << "│\n";
        cout << "│    Hall:      " << left << setw(49) << hallNum << "│\n";
        cout << "│    Seat:      Row " << seatRow << ", Col " << left << setw(38) << seatCol << "│\n";
        cout << "│    Type:      " << left << setw(49) << (isVIP ? "VIP Priority" : "Normal") << "│\n";
        cout << "│    Showtime:  " << left << setw(49) << showtime << "│\n";
        cout << "│    Amount:    $" << left << setw(47) << fixed << setprecision(2) << payment.amount << " │\n";
        cout << "│    Payment:   " << left << setw(49) << payment.method << "│\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
    }

    void generateTicket(const string& movieTitle) const {

        printBanner("YOUR CINEMA TICKET");

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│                        CINEMA TICKET                           │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Booking ID:  " << left << setw(49) << bookingID << "│\n";
        cout << "│  Movie:       " << left << setw(49) << movieTitle << "│\n";
        cout << "│  Hall:        " << left << setw(49) << hallNum << "│\n";
        cout << "│  Seat:        Row " << seatRow << ", Col " << left << setw(38) << seatCol << "│\n";
        cout << "│  Showtime:    " << left << setw(49) << showtime << "│\n";
        cout << "│  Customer:    " << left << setw(49) << customerName << "│\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Amount Paid: $" << left << setw(48) << fixed << setprecision(2) << payment.amount << "│\n";
        cout << "│  Payment:     " << left << setw(49) << payment.method << "│\n";
        cout << "│  Transaction: " << left << setw(49) << payment.transactionID << "│\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";

        char* dt = ctime(&bookingTime);
        string dateStr(dt);
        dateStr.pop_back();
        cout << "│  Booked:      " << left << setw(49) << dateStr << "│\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";
        cout << "\n  ℹ  Please arrive 15 minutes before showtime.\n";
    }

    json toJSON() const {
        return json{
            {"bookingID", bookingID},
            {"customerID", customerID},
            {"customerName", customerName},
            {"movieID", movieID},
            {"hallNum", hallNum},
            {"seatRow", seatRow},
            {"seatCol", seatCol},
            {"isVIP", isVIP},
            {"showtime", showtime},
            {"cancelled", cancelled},
            {"payment", payment.toJSON()},
            {"bookingTime", (long long)bookingTime}
        };
    }

    static Booking fromJSON(const json& j) {
        Booking b(j["bookingID"], j["customerID"], j["customerName"],
                  j["movieID"], j["hallNum"], j["seatRow"], j["seatCol"],
                  j["isVIP"], j["showtime"]);
        b.cancelled = j["cancelled"];
        b.payment = Payment::fromJSON(j["payment"]);
        b.bookingTime = j["bookingTime"];
        return b;
    }
};

struct QNode {

    Booking b;
    QNode* next;

    QNode(Booking bk) : b(bk), next(nullptr) {}
};

class BookingQueue {

    private:

    QNode *front, *rear;
    int sz;

    public:

    BookingQueue() : front(nullptr), rear(nullptr), sz(0) {}

    ~BookingQueue() {
        while (front) {
            QNode* temp = front;
            front = front->next;
            delete temp;
        }
    }

    void enqueue(Booking b) {
        QNode* n = new QNode(b);
        if (!rear) front = rear = n;
        else {
            rear->next = n;
            rear = n;
        }
        sz++;
    }

    Booking dequeue() {
        if (!front) return Booking();
        QNode* t = front;
        Booking b = front->b;
        front = front->next;
        if (!front) rear = nullptr;
        delete t;
        sz--;
        return b;
    }

    bool isEmpty() { return !front; }

    void display() {
        if (!front) {
            printWarning("No normal bookings in queue.");
            return;
        }

        int totalCount = 0;
        int cancelledCount = 0;
        QNode* temp = front;
        while (temp) {
            totalCount++;
            if (temp->b.cancelled) cancelledCount++;
            temp = temp->next;
        }

        printSection("NORMAL BOOKING QUEUE");
        cout << "┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  Total: " << totalCount << " | Active: " << (totalCount - cancelledCount)
             << " | Cancelled: " << cancelledCount << string(30, ' ') << "│\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";

        QNode* t = front;
        while (t) {
            t->b.display();
            t = t->next;
        }
        cout << "└────────────────────────────────────────────────────────────────┘\n";
    }

    int size() { return sz; }

    vector<Booking> getAllBookings() {
        vector<Booking> bookings;
        QNode* t = front;
        while (t) {
            bookings.push_back(t->b);
            t = t->next;
        }
        return bookings;
    }

    bool cancelBooking(int bookingID) {
        QNode* curr = front;
        while (curr) {
            if (curr->b.bookingID == bookingID && !curr->b.cancelled) {
                curr->b.cancelled = true;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    Booking* findBooking(int bookingID) {
        QNode* curr = front;
        while (curr) {
            if (curr->b.bookingID == bookingID) {
                return &curr->b;
            }
            curr = curr->next;
        }
        return nullptr;
    }
};

class VIPBooking {

    public:

    Booking b;
    int priority;

    VIPBooking() : priority(0) {}
    VIPBooking(Booking bk, int p) : b(bk), priority(p) {}

    json toJSON() const {
        return json{
            {"booking", b.toJSON()},
            {"priority", priority}
        };
    }

    static VIPBooking fromJSON(const json& j) {
        return VIPBooking(Booking::fromJSON(j["booking"]), j["priority"]);
    }
};


class MaxHeap {

    private:

    static const int MAX = 100;
    VIPBooking heap[MAX];
    int sz;

    void heapUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (heap[i].priority > heap[p].priority) {
                swap(heap[i], heap[p]);
                i = p;
            } else break;
        }
    }

    void heapDown(int i) {
        while (true) {
            int lg = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < sz && heap[l].priority > heap[lg].priority) lg = l;
            if (r < sz && heap[r].priority > heap[lg].priority) lg = r;
            if (lg != i) {
                swap(heap[i], heap[lg]);
                i = lg;
            } else break;
        }
    }

    public:

    MaxHeap() : sz(0) {}

    void insert(VIPBooking v) {
        if (sz >= MAX) {
            printError("VIP queue is full!");
            return;
        }
        heap[sz] = v;
        heapUp(sz);
        sz++;
    }

    VIPBooking extractMax() {
        if (sz == 0) return VIPBooking();
        VIPBooking m = heap[0];
        heap[0] = heap[sz - 1];
        sz--;
        heapDown(0);
        return m;
    }

    bool isEmpty() { return sz == 0; }

    void display() {
        if (sz == 0) {
            printWarning("No VIP bookings in queue.");
            return;
        }

        int totalCount = sz;
        int cancelledCount = 0;
        for (int i = 0; i < sz; i++) {
            if (heap[i].b.cancelled) cancelledCount++;
        }

        printSection("VIP PRIORITY QUEUE");
        cout << "┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  Total: " << totalCount << " | Active: " << (totalCount - cancelledCount)
             << " | Cancelled: " << cancelledCount << string(30, ' ') << "│\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";

        for (int i = 0; i < sz; i++) {
            heap[i].b.display();
            cout << "│    Priority:  " << left << setw(48) << heap[i].priority << " │\n";
            cout << "├────────────────────────────────────────────────────────────────┤\n";
        }
        cout << "└────────────────────────────────────────────────────────────────┘\n";
    }

    int size() { return sz; }

    vector<VIPBooking> getAllVIPBookings() {
        vector<VIPBooking> bookings;
        for (int i = 0; i < sz; i++) {
            bookings.push_back(heap[i]);
        }
        return bookings;
    }

    bool cancelBooking(int bookingID) {
        for (int i = 0; i < sz; i++) {
            if (heap[i].b.bookingID == bookingID && !heap[i].b.cancelled) {
                heap[i].b.cancelled = true;
                return true;
            }
        }
        return false;
    }

    VIPBooking* findBooking(int bookingID) {
        for (int i = 0; i < sz; i++) {
            if (heap[i].b.bookingID == bookingID) {
                return &heap[i];
            }
        }
        return nullptr;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// SEAT MATRIX
// ═══════════════════════════════════════════════════════════════════════════

class SeatMatrix {

    private:

    static const int ROWS = 8, COLS = 10;
    char seats[ROWS][COLS];
    int hallNum;
    bool maintenance;

    int calculateSeatScore(int row, int col) const {
        if (seats[row][col] != 'A') return -1;

        int score = 100;

        int colDistFromCenter = abs(col - 5);
        score -= colDistFromCenter * 5;

        if (row <= 1) score -= 30;
        else if (row >= 3 && row <= 4) score += 20;
        else if (row >= 6) score -= 10;

        return score;
    }

    int calculateTotalScore(const vector<pair<int, int>>& seatList) const {
        int total = 0;
        for (const auto& seat : seatList) {
            total += calculateSeatScore(seat.first, seat.second);
        }
        return total;
    }

    public:

    SeatMatrix(int h) : hallNum(h), maintenance(false) {
        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
                seats[i][j] = 'A';
    }

    vector<pair<int, int>> recommendSeats(int groupSize) {
        vector<pair<int, int>> recommendations;

        if (groupSize <= 0 || groupSize > 10) {
            return recommendations;
        }

        for (int row = 0; row < ROWS; row++) {
            for (int col = 0; col <= COLS - groupSize; col++) {
                bool allAvailable = true;
                for (int k = 0; k < groupSize; k++) {
                    if (seats[row][col + k] != 'A') {
                        allAvailable = false;
                        break;
                    }
                }

                if (allAvailable) {
                    int totalScore = 0;
                    for (int k = 0; k < groupSize; k++) {
                        totalScore += calculateSeatScore(row, col + k);
                    }

                    vector<pair<int, int>> currentOption;
                    for (int k = 0; k < groupSize; k++) {
                        currentOption.push_back({row, col + k});
                    }

                    if (recommendations.empty() ||
                        totalScore > calculateTotalScore(recommendations)) {
                        recommendations = currentOption;
                    }
                }
            }
        }

        if (recommendations.empty()) {
            vector<pair<int, pair<int, int>>> seatScores;

            for (int row = 0; row < ROWS; row++) {
                for (int col = 0; col < COLS; col++) {
                    int score = calculateSeatScore(row, col);
                    if (score >= 0) {
                        seatScores.push_back({score, {row, col}});
                    }
                }
            }

            sort(seatScores.begin(), seatScores.end(),
                 [](const auto& a, const auto& b) { return a.first > b.first; });

            for (int i = 0; i < min(groupSize, (int)seatScores.size()); i++) {
                recommendations.push_back(seatScores[i].second);
            }
        }

        return recommendations;
    }

    void displayRecommendations(int groupSize) {
        vector<pair<int, int>> recs = recommendSeats(groupSize);

        if (recs.empty()) {
            printWarning("No suitable seats available for your group!");
            return;
        }

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│   SMART SEAT RECOMMENDATIONS                                   │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";

        map<int, vector<int>> rowGroups;
        for (const auto& seat : recs) {
            rowGroups[seat.first].push_back(seat.second);
        }

        for (const auto& rowGroup : rowGroups) {
            int row = rowGroup.first;
            const auto& cols = rowGroup.second;

            cout << "│  Row " << char('A' + row) << " → Seats ";
            for (size_t i = 0; i < cols.size(); i++) {
                cout << (cols[i] + 1);
                if (i < cols.size() - 1) cout << ", ";
            }
            cout << string(50 - cols.size() * 3, ' ') << "│\n";
        }

        cout << "└────────────────────────────────────────────────────────────────┘\n";

        cout << "\n  💡 Tip: These seats offer the best viewing experience!\n";
        cout << "      Center seats with optimal distance from screen.\n";
    }

    void display() {
        printSection("HALL " + to_string(hallNum) + " - SEAT MAP");

        if (maintenance) {
            cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
            cout << "│  ⚠  MAINTENANCE MODE - HALL TEMPORARILY CLOSED                 │\n";
            cout << "└────────────────────────────────────────────────────────────────┘\n";
        }

        cout << "\n                          [ S C R E E N ]\n\n";
        cout << "         ";
        for (int j = 0; j < COLS; j++) {
            cout << setw(6) << (j + 1);
        }
        cout << "\n\n";

        for (int i = 0; i < ROWS; i++) {
            cout << "  " << char('A' + i) << "   ";
            for (int j = 0; j < COLS; j++) {
                if (seats[i][j] == 'A') cout << " [   ]";
                else if (seats[i][j] == 'B') cout << " [ X ]";
                else cout << " [ L ]";
            }
            cout << "\n";
        }

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│     [   ] Available   |   [ X ] Booked   |   [ L ] Locked      │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Total Capacity: " << left << setw(46) << (ROWS * COLS) << "│\n";
        cout << "│  Available:      " << left << setw(46) << getAvailable() << "│\n";
        cout << "│  Booked:         " << left << setw(46) << occupancy() << "│\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";
    }


    bool book(int r, int c) {
        if (maintenance) {
            printError("Hall is under maintenance!");
            return false;
        }
        if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
            printError("Invalid seat position!");
            return false;
        }
        if (seats[r][c] != 'A') {
            printError("Seat is unavailable!");
            return false;
        }
        seats[r][c] = 'B';
        return true;
    }

    bool freeSeat(int r, int c) {
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS && seats[r][c] == 'B') {
            seats[r][c] = 'A';
            return true;
        }
        return false;
    }

    void lock(int r, int c) {
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
            seats[r][c] = 'L';
        }
    }

    void unlock(int r, int c) {
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS && seats[r][c] == 'L') {
            seats[r][c] = 'A';
        }
    }

    void reset() {
        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
                seats[i][j] = 'A';
        maintenance = false;
        printSuccess("Hall reset successfully!");
    }

    void setMaint(bool m) {
        maintenance = m;
        if (m) printWarning("Hall set to maintenance mode.");
        else printSuccess("Hall is now active.");
    }

    int occupancy() {
        int c = 0;
        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
                if (seats[i][j] == 'B') c++;
        return c;
    }

    int getAvailable() {
        int c = 0;
        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
                if (seats[i][j] == 'A') c++;
        return c;
    }

    json toJSON() const {
        json seatData = json::array();
        for (int i = 0; i < ROWS; i++) {
            string row = "";
            for (int j = 0; j < COLS; j++) {
                row += seats[i][j];
            }
            seatData.push_back(row);
        }

        return json{
            {"hallNumber", hallNum},
            {"maintenance", maintenance},
            {"seats", seatData}
        };
    }

    void FromJSON(const json& j) {
        maintenance = j["maintenance"];
        json seatData = j["seats"];
        for (int i = 0; i < ROWS && i < (int)seatData.size(); i++) {
            string row = seatData[i];
            for (int col = 0; col < COLS && col < (int)row.length(); col++) {
                seats[i][col] = row[col];
            }
        }
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// FEEDBACK LINKED LIST
// ═══════════════════════════════════════════════════════════════════════════

class Feedback {

    public:

    int id, rating;
    string customer, comment;

    Feedback() : id(0), rating(0) {}
    Feedback(int i, string c, int r, string cm) : id(i), customer(c), rating(r), comment(cm) {}

    json toJSON() const {
        return json{
            {"feedbackID", id},
            {"customer", customer},
            {"rating", rating},
            {"comment", comment}
        };
    }

    static Feedback fromJSON(const json& j) {
        return Feedback(j["feedbackID"], j["customer"], j["rating"], j["comment"]);
    }

    void display() const {
        cout << "┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  Feedback #" << left << setw(52) << id << "│\n";
        cout << "│  Customer:  " << left << setw(51) << customer << "│\n";
        cout << "│  Rating:    " << left << setw(51) << rating + "/5" << "│\n";
        cout << "│  Comment:   " << left << setw(51) << comment.substr(0, 51) << "│\n";
        if (comment.length() > 51) {
            cout << "│             " << left << setw(51) << comment.substr(51) << "│\n";
        }
        cout << "└────────────────────────────────────────────────────────────────┘\n";
    }
};

struct FeedNode {

    Feedback f;
    FeedNode* next;

    FeedNode(Feedback fd) : f(fd), next(nullptr) {}
};

class FeedbackList {

    private:

    FeedNode* head;
    int cnt;

    public:

    FeedbackList() : head(nullptr), cnt(0) {}

    ~FeedbackList() {
        while (head) {
            FeedNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void add(Feedback f) {
        FeedNode* n = new FeedNode(f);
        if (!head) head = n;
        else {
            FeedNode* t = head;
            while (t->next) t = t->next;
            t->next = n;
        }
        cnt++;
    }

    void display() {
        if (!head) {
            printWarning("No feedback available.");
            return;
        }
        printSection("CUSTOMER FEEDBACK");
        FeedNode* c = head;
        while (c) {
            c->f.display();
            c = c->next;
        }
    }

    int getCount() const { return cnt; }

    vector<Feedback> getAllFeedback() {
        vector<Feedback> feedback;
        FeedNode* c = head;
        while (c) {
            feedback.push_back(c->f);
            c = c->next;
        }
        return feedback;
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// FILE MANAGER
// ═══════════════════════════════════════════════════════════════════════════

class FileManager {

    public:

    static bool saveMovies(AVLTree& tree) {
        try {
            json j = json::array();
            vector<Movie*> movies = tree.getAllMovies();
            for (Movie* m : movies) {
                j.push_back(m->toJSON());
            }

            ofstream file("JSON Files/movies.json");
            if (!file.is_open()) return false;
            file << j.dump(2);
            file.close();
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool loadMovies(AVLTree& tree) {
        try {
            ifstream file("JSON Files/movies.json");
            if (!file.is_open()) return false;

            json j;
            file >> j;
            file.close();

            for (auto& item : j) {
                tree.addMovie(Movie::fromJSON(item));
            }
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool saveMembers(HashTable& members) {
        try {
            json j = json::array();
            vector<Member*> memList = members.getAllMembers();
            for (Member* m : memList) {
                j.push_back(m->toJSON());
            }

            ofstream file("JSON Files/members.json");
            if (!file.is_open()) return false;
            file << j.dump(2);
            file.close();
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool loadMembers(HashTable& members) {
        try {
            ifstream file("JSON Files/members.json");
            if (!file.is_open()) return false;

            json j;
            file >> j;
            file.close();

            for (auto& item : j) {
                members.insert(Member::fromJSON(item));
            }
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool saveStaff(StaffHashTable& staff) {
        try {
            json j = json::array();
            vector<Staff*> staffList = staff.getAllStaff();
            for (Staff* s : staffList) {
                j.push_back(s->toJSON());
            }

            ofstream file("JSON Files/staff.json");
            if (!file.is_open()) return false;
            file << j.dump(2);
            file.close();
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool loadStaff(StaffHashTable& staff) {
        try {
            ifstream file("JSON Files/staff.json");
            if (!file.is_open()) return false;

            json j;
            file >> j;
            file.close();

            for (auto& item : j) {
                staff.insert(Staff::fromJSON(item));
            }
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool saveHallSeats(SeatMatrix* halls[], int numHalls) {
        try {
            json j = json::array();
            for (int i = 0; i < numHalls; i++) {
                j.push_back(halls[i]->toJSON());
            }

            ofstream file("JSON Files/halls.json");
            if (!file.is_open()) return false;
            file << j.dump(2);
            file.close();
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool loadHallSeats(SeatMatrix* halls[], int numHalls) {
        try {
            ifstream file("JSON Files/halls.json");
            if (!file.is_open()) return false;

            json j;
            file >> j;
            file.close();

            for (int i = 0; i < numHalls && i < (int)j.size(); i++) {
                halls[i]->FromJSON(j[i]);
            }
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool saveBookings(BookingQueue& normalQ, MaxHeap& vipQ) {
        try {
            json j;
            j["normalBookings"] = json::array();
            j["vipBookings"] = json::array();

            vector<Booking> normalBookings = normalQ.getAllBookings();
            for (auto& b : normalBookings) {
                j["normalBookings"].push_back(b.toJSON());
            }

            vector<VIPBooking> vipBookings = vipQ.getAllVIPBookings();
            for (auto& vb : vipBookings) {
                j["vipBookings"].push_back(vb.toJSON());
            }

            ofstream file("JSON Files/bookings.json");
            if (!file.is_open()) return false;
            file << j.dump(2);
            file.close();
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool loadBookings(BookingQueue& normalQ, MaxHeap& vipQ) {
        try {
            ifstream file("JSON Files/bookings.json");
            if (!file.is_open()) return false;

            json j;
            file >> j;
            file.close();

            if (j.contains("normalBookings")) {
                for (auto& item : j["normalBookings"]) {
                    normalQ.enqueue(Booking::fromJSON(item));
                }
            }

            if (j.contains("vipBookings")) {
                for (auto& item : j["vipBookings"]) {
                    vipQ.insert(VIPBooking::fromJSON(item));
                }
            }
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool saveFeedbacks(FeedbackList& feedbacks) {
        try {
            json j = json::array();
            vector<Feedback> list = feedbacks.getAllFeedback();
            for (auto& f : list) {
                j.push_back(f.toJSON());
            }

            ofstream file("JSON Files/feedbacks.json");
            if (!file.is_open()) return false;
            file << j.dump(2);
            file.close();
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool loadFeedbacks(FeedbackList& feedbacks) {
        try {
            ifstream file("JSON Files/feedbacks.json");
            if (!file.is_open()) return false;

            json j;
            file >> j;
            file.close();

            for (auto& item : j) {
                feedbacks.add(Feedback::fromJSON(item));
            }
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool saveAdminCredentials(const string& username, const string& password) {
        try {
            json j = {
                {"username", username},
                {"password", password}
            };

            ofstream file("JSON Files/admin.json");
            if (!file.is_open()) return false;
            file << j.dump(2);
            file.close();
            return true;
        } catch (...) {
            return false;
        }
    }

    static bool loadAdminCredentials(string& username, string& password) {
        try {
            ifstream file("JSON Files/admin.json");
            if (!file.is_open()) {
                username = "admin";
                password = "admin123";
                saveAdminCredentials(username, password);
                return false;
            }

            json j;
            file >> j;
            file.close();

            username = j["username"];
            password = j["password"];
            return true;
        } catch (...) {
            username = "admin";
            password = "admin123";
            return false;
        }
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// ID MANAGER
// ═══════════════════════════════════════════════════════════════════════════

class IDManager {

    public:

    static int nextMovieID;
    static int nextBookingID;
    static int nextVIPBookingID;
    static int nextFeedbackID;
    static int nextMemberID;
    static int nextStaffID;

    static void initializeFromData(AVLTree& movies, BookingQueue& normalQ, MaxHeap& vipQ, FeedbackList& feedbacks,
                                   HashTable& members, StaffHashTable& staff) {

        vector<Movie*> movieList = movies.getAllMovies();
        for (const auto* mv : movieList) {
            if (mv->movieID >= nextMovieID) {
                nextMovieID = mv->movieID + 1;
            }
        }

        vector<Booking> normalBookings = normalQ.getAllBookings();
        for (const auto& b : normalBookings) {
            if (b.bookingID >= nextBookingID) {
                nextBookingID = b.bookingID + 1;
            }
        }

        vector<VIPBooking> vipBookings = vipQ.getAllVIPBookings();
        for (const auto& vb : vipBookings) {
            if (vb.b.bookingID >= nextVIPBookingID) {
                nextVIPBookingID = vb.b.bookingID + 1;
            }
        }

        vector<Feedback> fbList = feedbacks.getAllFeedback();
        for (const auto& f : fbList) {
            if (f.id >= nextFeedbackID) {
                nextFeedbackID = f.id + 1;
            }
        }

        vector<Member*> memberList = members.getAllMembers();
        for (const auto* m : memberList) {
            if (m->memberID >= nextMemberID) {
                nextMemberID = m->memberID + 1;
            }
        }

        vector<Staff*> staffList = staff.getAllStaff();
        for (const auto* s : staffList) {
            if (s->staffID >= nextStaffID) {
                nextStaffID = s->staffID + 1;
            }
        }

        if (nextMovieID < 10001) nextMovieID = 10001;
        if (nextBookingID < 10001) nextBookingID = 10001;
        if (nextVIPBookingID < 10001) nextVIPBookingID = 10001;
        if (nextFeedbackID < 10001) nextFeedbackID = 10001;
        if (nextMemberID < 10001) nextMemberID = 10001;
        if (nextStaffID < 10001) nextStaffID = 10001;
    }

    static int getNextMovieID() { return nextMovieID++; }
    static int getNextBookingID() { return nextBookingID++; }
    static int getNextVIPBookingID() { return nextVIPBookingID++; }
    static int getNextFeedbackID() { return nextFeedbackID++; }
    static int getNextMemberID() { return nextMemberID++; }
    static int getNextStaffID() { return nextStaffID++; }
};

int IDManager::nextMovieID = 10001;
int IDManager::nextBookingID = 10001;
int IDManager::nextVIPBookingID = 10001;
int IDManager::nextFeedbackID = 10001;
int IDManager::nextMemberID = 10001;
int IDManager::nextStaffID = 10001;


// ═══════════════════════════════════════════════════════════════════════════
// ADMIN PANEL
// ═══════════════════════════════════════════════════════════════════════════

class AdminPanel {

    private:

    string username, password;
    AVLTree& movies;
    HashTable& members;
    StaffHashTable& staff;
    BookingQueue& normalQ;
    MaxHeap& vipQ;
    FeedbackList& feedback;
    SeatMatrix* halls[5];

    void movieManagementMenu() {
        while (true) {
             
            printBanner("MOVIE MANAGEMENT");
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║  [1]  Add New Movie                                            ║\n";
            cout << "║  [2]  Delete Movie                                             ║\n";
            cout << "║  [3]  Update Movie                                             ║\n";
            cout << "║  [4]  View All Movies                                          ║\n";
            cout << "║  [5]  Search Movie                                             ║\n";
            cout << "║  [0]  Back                                                     ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";

            int ch;
            cin >> ch;
            if (!validateInput(0, 5, ch)) {
                pause();
                continue;
            }

            if (ch == 0) break;

            if (ch == 1) {
                int id, dur, rating;
                string title, genre;

                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  ADD NEW MOVIE                                                 │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";

                cin.ignore();
                cout << "  Title: ";
                getline(cin, title);
                cout << "  Genre: ";
                getline(cin, genre);
                cout << "  Duration (minutes): ";
                cin >> dur;
                cout << "  Rating (0-10): ";
                cin >> rating;

                Movie m(IDManager::getNextMovieID(), title, genre, dur, rating);

                cout << "\n  Add showtimes (enter 0 to finish):\n";
                while (true) {
                    string time;
                    cout << "  Showtime (HH:MM): ";
                    cin >> time;
                    if (time == "0") break;
                    m.addShowtime(time);
                }

                movies.addMovie(m);
                printSuccess("Movie added successfully!");
                FileManager::saveMovies(movies);
                pause();
            } else if (ch == 2) {
                int id;
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  DELETE MOVIE                                                  │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                cout << "  Movie ID: ";
                cin >> id;

                Movie* m = movies.searchMovie(id);
                if (!m) {
                    printError("Movie not found!");
                } else {
                    movies.removeMovie(id);
                    printSuccess("Movie deleted successfully!");
                    FileManager::saveMovies(movies);
                }
                pause();
            } else if (ch == 3) {
                int id;
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  UPDATE MOVIE                                                  │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                cout << "  Movie ID: ";
                cin >> id;

                Movie* m = movies.searchMovie(id);
                if (!m) {
                    printError("Movie not found!");
                } else {
                    m->display();
                    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                    cout << "│  (1)  Update Rating                                            │\n";
                    cout << "│  (2)  Add Showtime                                             │\n";
                    cout << "└────────────────────────────────────────────────────────────────┘\n";
                    cout << "  Choice: ";
                    int uch;
                    cin >> uch;
                    if (uch == 1) {
                        int nr;
                        cout << "  New Rating: ";
                        cin >> nr;
                        m->rating = nr;
                        printSuccess("Rating updated!");
                    } else if (uch == 2) {
                        string time;
                        cin.ignore();
                        cout << "  New Showtime: ";
                        getline(cin, time);
                        m->addShowtime(time);
                        printSuccess("Showtime added!");
                    }
                    FileManager::saveMovies(movies);
                }
                pause();
            } else if (ch == 4) {
                vector<Movie*> movieList = movies.getAllMovies();
                displayPaginatedList<Movie>(movieList, 
                    [](const Movie* m) { m->display(); },
                    "ALL MOVIES", 5);
            } else if (ch == 5) {
                int id;
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  SEARCH MOVIE                                                  │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                cout << "  Movie ID: ";
                cin >> id;

                Movie* m = movies.searchMovie(id);
                if (!m) {
                    printError("Movie not found!");
                } else {
                    m->display();
                }
                pause();
            }
        }
    }

    void staffManagementMenu() {
        while (true) {
             
            printBanner("STAFF MANAGEMENT");
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║  [1]  Recruit New Staff                                        ║\n";
            cout << "║  [2]  Remove Staff                                             ║\n";
            cout << "║  [3]  Update Staff                                             ║\n";
            cout << "║  [4]  View All Staff                                           ║\n";
            cout << "║  [0]  Back                                                     ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";

            int ch;
            cin >> ch;
            if (!validateInput(0, 4, ch)) {
                pause();
                continue;
            }

            if (ch == 0) break;

            if (ch == 1) {
                string name, user, pass;
                double salary;
                cin.ignore();
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  RECRUIT STAFF                                                 │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                cout << "  Full Name: ";
                getline(cin, name);
                cout << "  Username: ";
                cin >> user;
                cout << "  Password: ";
                cin >> pass;
                cout << "  Salary: $";
                cin >> salary;
                if (salary < 0) salary = 3000.0;

                int id = IDManager::getNextStaffID();
                staff.insert(Staff(id, user, pass, name, salary));
                printSuccess("Staff recruited! ID: " + to_string(id));
                FileManager::saveStaff(staff);
                pause();
            } else if (ch == 2) {
                int id;
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  REMOVE STAFF                                                  │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                cout << "  Staff ID: ";
                cin >> id;

                if (staff.remove(id)) {
                    printSuccess("Staff removed!");
                    FileManager::saveStaff(staff);
                } else {
                    printError("Staff not found!");
                }
                pause();
            } else if (ch == 3) {
                int id;
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  UPDATE STAFF                                                  │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                cout << "  Staff ID: ";
                cin >> id;

                Staff* s = staff.searchByID(id);
                if (!s) {
                    printError("Staff not found!");
                } else {
                    s->display();
                    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                    cout << "│  What to update?                                               │\n";
                    cout << "│  (1)  Name                                                     │\n";
                    cout << "│  (2)  Username                                                 │\n";
                    cout << "│  (3)  Password                                                 │\n";
                    cout << "│  (4)  Salary                                                   │\n";
                    cout << "└────────────────────────────────────────────────────────────────┘\n";
                    cout << "  Choice: ";
                    int updateChoice;
                    cin >> updateChoice;

                    if (updateChoice == 1) {
                        cin.ignore();
                        cout << "  New Name: ";
                        string newName;
                        getline(cin, newName);
                        s->name = newName;
                        printSuccess("Name updated!");
                    } else if (updateChoice == 2) {
                        cout << "  New Username: ";
                        string newUser;
                        cin >> newUser;
                        s->username = newUser;
                        printSuccess("Username updated!");
                    } else if (updateChoice == 3) {
                        cout << "  New Password: ";
                        string newPass;
                        cin >> newPass;
                        s->password = newPass;
                        printSuccess("Password updated!");
                    } else if (updateChoice == 4) {
                        cout << "  New Salary: $";
                        double newSalary;
                        cin >> newSalary;
                        if (newSalary >= 0) {
                            s->salary = newSalary;
                            printSuccess("Salary updated!");
                        } else {
                            printError("Invalid salary!");
                        }
                    } else {
                        printError("Invalid choice!");
                    }
                    FileManager::saveStaff(staff);
                }
                pause();
            } else if (ch == 4) {
                 
                vector<Staff*> staffList = staff.getAllStaff();
                displayPaginatedList<Staff>(staffList,
                    [](const Staff* s) { s->display(); },
                    "ALL STAFF", 5);
            }
        }
    }

    void membershipManagementMenu() {
        while (true) {
             
            printBanner("MEMBERSHIP MANAGEMENT");
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║  [1]  View All Members                                           ║\n";
            cout << "║  [2]  Search Member                                              ║\n";
            cout << "║  [3]  Remove Member                                              ║\n";
            cout << "║  [4]  Reset Member PIN                                           ║\n";
            cout << "║  [0]  Back                                                       ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";

            int ch;
            cin >> ch;
            if (!validateInput(0, 4, ch)) {
                pause();
                continue;
            }

            if (ch == 0) break;

            if (ch == 1) {
                 
                vector<Member*> memberList = members.getAllMembers();
                displayPaginatedList<Member>(memberList,
                    [](const Member* m) { m->display(); },
                    "ALL MEMBERS", 5);
            } else if (ch == 2) {
                int id;
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  SEARCH MEMBER                                                 │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                cout << "  Member ID: ";
                cin >> id;

                Member* m = members.search(id);
                if (!m) {
                    printError("Member not found!");
                } else {
                    m->display();
                }
                pause();
            } else if (ch == 3) {
                int id;
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  REMOVE MEMBER                                                 │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                cout << "  Member ID: ";
                cin >> id;

                if (members.remove(id)) {
                    printSuccess("Member removed!");
                    FileManager::saveMembers(members);
                } else {
                    printError("Member not found!");
                }
                pause();
            } else if (ch == 4) {
                int id;
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  RESET PIN                                                     │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                cout << "  Member ID: ";
                cin >> id;

                Member* m = members.search(id);
                if (!m) {
                    printError("Member not found!");
                } else {
                    string newPin = "";
                    for (int i = 0; i < 4; i++) newPin += char('0' + rand() % 10);
                    m->pin = newPin;
                    printSuccess("New PIN: " + newPin);
                    FileManager::saveMembers(members);
                }
                pause();
            }
        }
    }

    void hallManagementMenu() {
        while (true) {
             
            printBanner("HALL & SEAT MANAGEMENT");
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║  [1]  View Hall Seats                                          ║\n";
            cout << "║  [2]  Reset Hall                                               ║\n";
            cout << "║  [3]  Lock Seat                                                ║\n";
            cout << "║  [4]  Unlock Seat                                              ║\n";
            cout << "║  [5]  Set Maintenance Mode                                     ║\n";
            cout << "║  [0]  Back                                                     ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";

            int ch;
            cin >> ch;
            if (!validateInput(0, 5, ch)) {
                pause();
                continue;
            }

            if (ch == 0) break;

            int hall;
            if (ch >= 1 && ch <= 5) {
                cout << "  Hall Number (1-5): ";
                cin >> hall;
                if (!validateInput(1, 5, hall)) {
                    pause();
                    continue;
                }
                hall--;
            }

            if (ch == 1) {
                 
                halls[hall]->display();
                pause();
            } else if (ch == 2) {
                halls[hall]->reset();
                FileManager::saveHallSeats(halls, 5);
                pause();
            } else if (ch == 3) {
                int r, c;
                cout << "  Row (0-7): ";
                cin >> r;
                cout << "  Col (0-9): ";
                cin >> c;
                halls[hall]->lock(r, c);
                printSuccess("Seat locked!");
                FileManager::saveHallSeats(halls, 5);
                pause();
            } else if (ch == 4) {
                int r, c;
                cout << "  Row (0-7): ";
                cin >> r;
                cout << "  Col (0-9): ";
                cin >> c;
                halls[hall]->unlock(r, c);
                printSuccess("Seat unlocked!");
                FileManager::saveHallSeats(halls, 5);
                pause();
            } else if (ch == 5) {
                int mode;
                cout << "  Maintenance (1=On/0=Off): ";
                cin >> mode;
                halls[hall]->setMaint(mode);
                FileManager::saveHallSeats(halls, 5);
                pause();
            }
        }
    }

    void analyticsMenu() {
        while (true) {
             
            printBanner("ANALYTICS & REPORTS");
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║  [1]  General Statistics                                       ║\n";
            cout << "║  [2]  Sales & Revenue Dashboard                                ║\n";
            cout << "║  [0]  Back                                                     ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";

            int ch;
            cin >> ch;
            if (!validateInput(0, 2, ch)) {
                pause();
                continue;
            }

            if (ch == 0) break;

            if (ch == 1) {
                showGeneralStatistics();
            } else if (ch == 2) {
                showRevenueAnalytics(); // NEW
            }
        }
    }

    void showGeneralStatistics() {
         
        printBanner("GENERAL STATISTICS");

        int totalBookings = 0;
        int activeBookings = 0;
        int cancelledBookings = 0;

        vector<Booking> normalBookings = normalQ.getAllBookings();
        for (const auto& b : normalBookings) {
            totalBookings++;
            if (b.cancelled) cancelledBookings++;
            else activeBookings++;
        }

        vector<VIPBooking> vipBookings = vipQ.getAllVIPBookings();
        int totalVIPBookings = vipBookings.size();
        for (const auto& vb : vipBookings) {
            totalBookings++;
            if (vb.b.cancelled) cancelledBookings++;
            else activeBookings++;
        }

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  MOVIE STATISTICS                                              │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Total Movies:    " << left << setw(44) << movies.getCount() << " │\n";

        Movie* mb = movies.getMostBooked();
        if (mb) {
            cout << "│  Most Booked:     " << left << setw(44) << (mb->title + " (" + to_string(mb->bookingCount) + " bookings)") << " │\n";
        }

        Movie* hr = movies.getHighestRated();
        if (hr) {
            cout << "│  Highest Rated:   " << left << setw(44) << (hr->title + " (" + to_string(hr->rating) + "/10)") << " │\n";
        }
        cout << "└────────────────────────────────────────────────────────────────┘\n";

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  BOOKING STATISTICS                                            │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Total Bookings:     " << left << setw(40) << totalBookings << "  │\n";
        cout << "│  Active Bookings:    " << left << setw(40) << activeBookings << "  │\n";
        cout << "│  Cancelled Bookings: " << left << setw(40) << cancelledBookings << "  │\n";
        cout << "│  Normal Queue:       " << left << setw(40) << normalQ.size() << "  │\n";
        cout << "│  VIP Bookings:       " << left << setw(40) << totalVIPBookings << "  │\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  MEMBERSHIP STATISTICS                                         │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Total Active Members: " << left << setw(38) << members.getCount() << "  │\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  STAFF STATISTICS                                              │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Total Staff Members:  " << left << setw(38) << staff.getCount() << "  │\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  HALL OCCUPANCY                                                │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        int totalOccupancy = 0;
        for (int i = 0; i < 5; i++) {
            int occ = halls[i]->occupancy();
            totalOccupancy += occ;
            float percent = (occ / 80.0f) * 100;
            cout << "│  Hall " << (i + 1) << ":  " << occ << "/80 seats ("
                 << fixed << setprecision(1) << percent << "%)";
            cout << string(62 - to_string(i + 1).length() - to_string(occ).length() - to_string((int)percent).length() - 25, ' ') << "  │\n";
        }
        cout << "│  Total:  " << totalOccupancy << "/400 seats ("
             << fixed << setprecision(1) << (totalOccupancy / 400.0f * 100) << "%)";
        cout << string(58 - to_string(totalOccupancy).length() - to_string((int)(totalOccupancy / 400.0f * 100)).length() - 20, ' ') << "│\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";

        pause();
    }

    void showRevenueAnalytics() {
         
        printBanner("SALES & REVENUE DASHBOARD");

        vector<Booking> normalBookings = normalQ.getAllBookings();
        vector<VIPBooking> vipBookings = vipQ.getAllVIPBookings();

        float totalRevenue = 0.0f;
        float normalRevenue = 0.0f;
        float vipRevenue = 0.0f;
        float todayRevenue = 0.0f;
        float monthRevenue = 0.0f;

        time_t now = time(0);
        tm* ltm = localtime(&now);
        int currentDay = ltm->tm_mday;
        int currentMonth = ltm->tm_mon + 1;
        int currentYear = ltm->tm_year + 1900;

        for (const auto& b : normalBookings) {
            if (!b.cancelled && b.payment.completed) {
                float amount = b.payment.amount;
                totalRevenue += amount;
                normalRevenue += amount;

                tm* bookingTm = localtime(&b.bookingTime);
                if (bookingTm->tm_mday == currentDay && 
                    bookingTm->tm_mon + 1 == currentMonth &&
                    bookingTm->tm_year + 1900 == currentYear) {
                    todayRevenue += amount;
                }

                if (bookingTm->tm_mon + 1 == currentMonth &&
                    bookingTm->tm_year + 1900 == currentYear) {
                    monthRevenue += amount;
                }
            }
        }

        for (const auto& vb : vipBookings) {
            if (!vb.b.cancelled && vb.b.payment.completed) {
                float amount = vb.b.payment.amount;
                totalRevenue += amount;
                vipRevenue += amount;

                tm* bookingTm = localtime(&vb.b.bookingTime);
                if (bookingTm->tm_mday == currentDay && 
                    bookingTm->tm_mon + 1 == currentMonth &&
                    bookingTm->tm_year + 1900 == currentYear) {
                    todayRevenue += amount;
                }

                if (bookingTm->tm_mon + 1 == currentMonth &&
                    bookingTm->tm_year + 1900 == currentYear) {
                    monthRevenue += amount;
                }
            }
        }

        map<int, float> movieRevenue;
        for (const auto& b : normalBookings) {
            if (!b.cancelled && b.payment.completed) {
                movieRevenue[b.movieID] += b.payment.amount;
            }
        }
        for (const auto& vb : vipBookings) {
            if (!vb.b.cancelled && vb.b.payment.completed) {
                movieRevenue[vb.b.movieID] += vb.b.payment.amount;
            }
        }

        int mostProfitableMovieID = 0;
        float maxMovieRevenue = 0.0f;
        for (const auto& entry : movieRevenue) {
            if (entry.second > maxMovieRevenue) {
                maxMovieRevenue = entry.second;
                mostProfitableMovieID = entry.first;
            }
        }

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  REVENUE OVERVIEW                                              │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Total Revenue:       $" << left << setw(40) << fixed << setprecision(2) << totalRevenue << "│\n";
        cout << "│  Today's Revenue:     $" << left << setw(40) << todayRevenue << "│\n";
        cout << "│  This Month:          $" << left << setw(40) << monthRevenue << "│\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  REVENUE BY BOOKING TYPE                                       │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Normal Bookings:     $" << left << setw(40) << normalRevenue << "│\n";
        
        if (totalRevenue > 0) {
            float normalPercent = (normalRevenue / totalRevenue) * 100;
            cout << "│    Percentage:        " << left << setw(41) << (to_string((int)normalPercent) + "%") << "│\n";
        }
        
        cout << "│                                                                │\n";
        cout << "│  VIP Bookings:        $" << left << setw(40) << vipRevenue << "│\n";
        
        if (totalRevenue > 0) {
            float vipPercent = (vipRevenue / totalRevenue) * 100;
            cout << "│    Percentage:        " << left << setw(41) << (to_string((int)vipPercent) + "%") << "│\n";
        }
        cout << "└────────────────────────────────────────────────────────────────┘\n";

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  PROFITABILITY ANALYSIS                                        │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        
        if (mostProfitableMovieID > 0) {
            Movie* mostProfitable = movies.searchMovie(mostProfitableMovieID);
            if (mostProfitable) {
                cout << "│  Most Profitable Movie:                                        │\n";
                cout << "│    " << left << setw(60) << mostProfitable->title << "│\n";
                cout << "│    Revenue: $" << left << setw(50) << maxMovieRevenue << "│\n";
                cout << "│    Bookings: " << left << setw(50) << mostProfitable->bookingCount << "│\n";
                
                if (mostProfitable->bookingCount > 0) {
                    float avgPerBooking = maxMovieRevenue / mostProfitable->bookingCount;
                    cout << "│    Avg per Booking: $" << left << setw(42) << avgPerBooking << "│\n";
                }
            }
        } else {
            cout << "│  No booking data available yet.                                │\n";
        }
        
        cout << "└────────────────────────────────────────────────────────────────┘\n";

        int totalActiveBookings = 0;
        for (const auto& b : normalBookings) {
            if (!b.cancelled) totalActiveBookings++;
        }
        for (const auto& vb : vipBookings) {
            if (!vb.b.cancelled) totalActiveBookings++;
        }
        if (totalActiveBookings > 0) {
            float avgRevenuePerBooking = totalRevenue / totalActiveBookings;
            
            cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
            cout << "│  PERFORMANCE METRICS                                           │\n";
            cout << "├────────────────────────────────────────────────────────────────┤\n";
            cout << "│  Average Revenue/Booking: $" << left << setw(36) << avgRevenuePerBooking << "│\n";
            cout << "│  Total Active Bookings:   " << left << setw(37) << totalActiveBookings << "│\n";
            cout << "└────────────────────────────────────────────────────────────────┘\n";
        }

        pause();
    }

    public:

    AdminPanel(string u, string p, AVLTree& m, HashTable& mb, StaffHashTable& s,
               BookingQueue& nq, MaxHeap& vq, FeedbackList& f)
        : username(u), password(p), movies(m), members(mb), staff(s),
          normalQ(nq), vipQ(vq), feedback(f) {
        for (int i = 0; i < 5; i++) halls[i] = new SeatMatrix(i + 1);
        FileManager::loadHallSeats(halls, 5);
    }

    ~AdminPanel() {
        for (int i = 0; i < 5; i++) delete halls[i];
    }

    bool login(string u, string p) {
        return u == username && p == password;
    }

    void menu() {
        while (true) {
             
            printBanner("ADMIN CONTROL PANEL");
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║  [1]  Movie Management                                         ║\n";
            cout << "║  [2]  Staff Management                                         ║\n";
            cout << "║  [3]  Membership Management                                    ║\n";
            cout << "║  [4]  Hall & Seat Management                                   ║\n";
            cout << "║  [5]  View All Bookings                                        ║\n";
            cout << "║  [6]  View Customer Feedback                                   ║\n";
            cout << "║  [7]  Analytics & Reports                                      ║\n";
            cout << "║  [0]  Logout                                                   ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";

            int ch;
            cin >> ch;
            if (!validateInput(0, 7, ch)) {
                pause();
                continue;
            }

            if (ch == 0) {
                printSuccess("Logged out successfully!");
                pause();
                break;
            }

            switch (ch) {
                case 1: movieManagementMenu(); break;
                case 2: staffManagementMenu(); break;
                case 3: membershipManagementMenu(); break;
                case 4: hallManagementMenu(); break;
                case 5: {
                    while (true) {
                         
                        printBanner("VIEW BOOKINGS");
                        cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
                        cout << "║  [1]  View Normal Bookings                                     ║\n";
                        cout << "║  [2]  View VIP Bookings                                        ║\n";
                        cout << "║  [0]  Back                                                     ║\n";
                        cout << "╚════════════════════════════════════════════════════════════════╝\n";
                        cout << "\n  Enter choice: ";
                        
                        int bookingChoice;
                        cin >> bookingChoice;
                        if (!validateInput(0, 2, bookingChoice)) {
                            pause();
                            continue;
                        }
                        
                        if (bookingChoice == 0) break;
                        
                        if (bookingChoice == 1) {
                            vector<Booking> normalBookings = normalQ.getAllBookings();
                            vector<Booking*> bookingPtrs;
                            for (auto& b : normalBookings) {
                                bookingPtrs.push_back(&b);
                            }
                            
                            if (!bookingPtrs.empty()) {
                                displayPaginatedList<Booking>(bookingPtrs,
                                    [](const Booking* b) {
                                        cout << "┌────────────────────────────────────────────────────────────────┐\n";
                                        b->display();
                                        cout << "└────────────────────────────────────────────────────────────────┘\n";
                                    },
                                    "NORMAL BOOKINGS", 3);
                            } else {
                                printWarning("No normal bookings found.");
                                pause();
                            }
                        } else if (bookingChoice == 2) {
                            vector<VIPBooking> vipBookings = vipQ.getAllVIPBookings();
                            vector<VIPBooking*> vipPtrs;
                            for (auto& vb : vipBookings) {
                                vipPtrs.push_back(&vb);
                            }
                            
                            if (!vipPtrs.empty()) {
                                displayPaginatedList<VIPBooking>(vipPtrs,
                                    [](const VIPBooking* vb) {
                                        cout << "┌────────────────────────────────────────────────────────────────┐\n";
                                        vb->b.display();
                                        cout << "│  Priority: " << vb->priority << string(51, ' ') << "│\n";
                                        cout << "└────────────────────────────────────────────────────────────────┘\n";
                                    },
                                    "VIP BOOKINGS", 3);
                            } else {
                                printWarning("No VIP bookings found.");
                                pause();
                            }
                        }
                    }
                    break;
                }
                case 6: {
                    vector<Feedback> allFeedback = feedback.getAllFeedback();

                    if (allFeedback.empty()) {
                        printWarning("No feedback available yet.");
                        pause();
                    } else {
                        vector<Feedback*> feedbackPtrs;
                        for (auto& f : allFeedback) {
                            feedbackPtrs.push_back(&f);
                        }

                        displayPaginatedList<Feedback>(feedbackPtrs,
                            [](const Feedback* f) {
                                f->display();
                            },
                            "CUSTOMER FEEDBACK", 5);
                    }
                    break;
                }
                case 7: analyticsMenu(); break;
            }
        }
    }
};

// ═══════════════════════════════════════════════════════════════════════════
// STAFF PANEL
// ═══════════════════════════════════════════════════════════════════════════

class StaffPanel {

    private:

    Staff* currentStaff;
    AVLTree& movies;
    BookingQueue& normalQ;
    MaxHeap& vipQ;
    SeatMatrix* halls[5];
    FeedbackList& feedback;

    public:

    StaffPanel(AVLTree& m, BookingQueue& nq, MaxHeap& vq, FeedbackList& f)
        : currentStaff(nullptr), movies(m), normalQ(nq), vipQ(vq), feedback(f) {
        for (int i = 0; i < 5; i++) halls[i] = new SeatMatrix(i + 1);
        FileManager::loadHallSeats(halls, 5);
    }

    ~StaffPanel() {
        for (int i = 0; i < 5; i++) delete halls[i];
    }

    void setStaff(Staff* s) { currentStaff = s; }

    void menu() {
        while (true) {
             
            printBanner("STAFF PANEL");
            cout << "\n  Logged in as: " << currentStaff->name << "\n";
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║  [1]  View Movies & Showtimes                                  ║\n";
            cout << "║  [2]  Assist Customer Booking                                  ║\n";
            cout << "║  [3]  View Current Bookings                                    ║\n";
            cout << "║  [4]  View Hall Seat Allocation                                ║\n";
            cout << "║  [5]  Set Hall Maintenance                                     ║\n";
            cout << "║  [6]  Add Customer Feedback                                    ║\n";
            cout << "║  [7]  View Customer Feedback                                   ║\n";
            cout << "║  [0]  Logout                                                   ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";

            int ch;
            cin >> ch;
            if (!validateInput(0, 7, ch)) {
                pause();
                continue;
            }

            if (ch == 0) {
                printSuccess("Logged out successfully!");
                pause();
                break;
            }

            if (ch == 1) {
                 
                movies.displayAll();
                pause();
            } else if (ch == 2) {
                 
                printSection("ASSIST CUSTOMER BOOKING");

                string name;
                int movieID, hall, row, col;

                cin.ignore();
                cout << "  Customer Name: ";
                getline(cin, name);
                cout << "  Movie ID: ";
                cin >> movieID;

                Movie* m = movies.searchMovie(movieID);
                if (!m) {
                    printError("Movie not found!");
                    pause();
                    continue;
                }

                cout << "  Hall (1-5): ";
                cin >> hall;
                if (!validateInput(1, 5, hall)) {
                    pause();
                    continue;
                }
                hall--;

                halls[hall]->display();
                
                cout << "\n    Would you like seat recommendations? (1=Yes/0=No): ";
                int wantRec;
                cin >> wantRec;
                
                if (wantRec == 1) {
                    int groupSize;
                    cout << "  Group size: ";
                    cin >> groupSize;
                    if (groupSize > 0 && groupSize <= 10) {
                        halls[hall]->displayRecommendations(groupSize);
                    }
                }

                cout << "\n  Row (0-7): ";
                cin >> row;
                cout << "  Col (0-9): ";
                cin >> col;

                if (halls[hall]->book(row, col)) {
                    if (m->showtimes.empty()) {
                        printError("No showtimes available!");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }

                    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                    cout << "│  Available Showtimes:                                          │\n";
                    cout << "└────────────────────────────────────────────────────────────────┘\n";
                    for (size_t i = 0; i < m->showtimes.size(); i++) {
                        cout << "  " << (i + 1) << ". " << m->showtimes[i] << "\n";
                    }
                    cout << "\n  Select showtime (1-" << m->showtimes.size() << "): ";
                    int showtimeChoice;
                    cin >> showtimeChoice;

                    if (showtimeChoice < 1 || showtimeChoice > (int)m->showtimes.size()) {
                        printError("Invalid showtime selection!");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }
                    string selectedShowtime = m->showtimes[showtimeChoice - 1];

                    float price = calculateDynamicPrice(m->basePrice, selectedShowtime, 
                                                       m->bookingCount, row, col);
                    
                    displayPricingBreakdown(m->basePrice, selectedShowtime, 
                                          m->bookingCount, row, col);

                    cout << "\n  Payment Methods:\n";
                    cout << "    1. Cash\n";
                    cout << "    2. Card\n";
                    cout << "    3. Wallet\n\n";
                    cout << "  Select payment method: ";
                    int paymentChoice;
                    cin >> paymentChoice;

                    string paymentMethod;
                    if (paymentChoice == 1) paymentMethod = "Cash";
                    else if (paymentChoice == 2) paymentMethod = "Card";
                    else if (paymentChoice == 3) paymentMethod = "Wallet";
                    else {
                        printError("Invalid payment method!");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }

                    Payment payment(paymentMethod, price);
                    if (!payment.process()) {
                        printError("Payment failed! Booking cancelled.");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }

                    Booking b(IDManager::getNextBookingID(), 0, name, movieID, hall + 1, row, col, false, selectedShowtime);
                    b.payment = payment;

                    normalQ.enqueue(b);
                    movies.incBooking(movieID);

                    b.generateTicket(m->title);

                    FileManager::saveBookings(normalQ, vipQ);
                    FileManager::saveMovies(movies);
                    FileManager::saveHallSeats(halls, 5);

                    printSuccess("Booking confirmed!");
                } else {
                    printWarning("Seat unavailable. Please choose another seat.");
                }
                pause();
            }
            else if (ch == 3) {
                 
                normalQ.display();
                vipQ.display();
                pause();
            }
            else if (ch == 4) {
                int hall;
                cout << "\n  Hall (1-5): ";
                cin >> hall;
                if (validateInput(1, 5, hall)) {
                     
                    halls[hall - 1]->display();
                }
                pause();
            }
            else if (ch == 5) {
                int hall, mode;
                cout << "\n  Hall (1-5): ";
                cin >> hall;
                if (!validateInput(1, 5, hall)) {
                    pause();
                    continue;
                }
                cout << "  Maintenance (1=On/0=Off): ";
                cin >> mode;
                halls[hall - 1]->setMaint(mode);
                FileManager::saveHallSeats(halls, 5);
                pause();
            }
            else if (ch == 6) {
                 
                printSection("CUSTOMER FEEDBACK");

                string comm;
                int rating;

                cout << "  Rating (1-5): ";
                cin >> rating;
                if (!validateInput(1, 5, rating)) {
                    pause();
                    continue;
                }
                cin.ignore();
                cout << "  Comment: ";
                getline(cin, comm);

                static int fid = 3000;
                feedback.add(Feedback(fid++, "Customer", rating, comm));
                printSuccess("Thank you for your feedback!");
                pause();
            }
            else if (ch == 7) {
                vector<Feedback> allFeedback = feedback.getAllFeedback();

                if (allFeedback.empty()) {
                    printWarning("No feedback available yet.");
                    pause();
                } else {
                    vector<Feedback*> feedbackPtrs;
                    for (auto& f : allFeedback) {
                        feedbackPtrs.push_back(&f);
                    }

                    displayPaginatedList<Feedback>(feedbackPtrs,
                        [](const Feedback* f) {
                            f->display();
                        },
                        "CUSTOMER FEEDBACK", 5);
                }
            }
        }
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// CUSTOMER PANEL
// ═══════════════════════════════════════════════════════════════════════════

class CustomerPanel {

    private:

    AVLTree& movies;
    HashTable& members;
    BookingQueue& normalQ;
    MaxHeap& vipQ;
    FeedbackList& feedback;
    SeatMatrix* halls[5];
    Member* currentMember;

    void normalCustomerMenu() {
        while (true) {
             
            printBanner("CUSTOMER MENU");
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║  [1]  View Movies & Showtimes                                  ║\n";
            cout << "║  [2]  View Seat Map                                            ║\n";
            cout << "║  [3]  Book Ticket                                              ║\n";
            cout << "║  [4]  Cancel My Booking                                        ║\n";
            cout << "║  [5]  Give Feedback                                            ║\n";
            cout << "║  [0]  Back                                                     ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";

            int ch;
            cin >> ch;
            if (!validateInput(0, 5, ch)) {
                pause();
                continue;
            }

            if (ch == 0) break;

            if (ch == 1) {
                 
                movies.displayAll();
                pause();
            }
            else if (ch == 2) {
                int hall;
                cout << "\n  Hall (1-5): ";
                cin >> hall;
                if (validateInput(1, 5, hall)) {
                     
                    halls[hall - 1]->display();
                }
                pause();
            }
            else if (ch == 3) {
                 
                printSection("BOOK TICKET");

                string name;
                int movieID, hall, row, col;

                cin.ignore();
                cout << "  Your Name: ";
                getline(cin, name);
                cout << "  Movie ID: ";
                cin >> movieID;

                Movie* m = movies.searchMovie(movieID);
                if (!m) {
                    printError("Movie not found!");
                    pause();
                    continue;
                }

                cout << "  Hall (1-5): ";
                cin >> hall;
                if (!validateInput(1, 5, hall)) {
                    pause();
                    continue;
                }
                hall--;

                halls[hall]->display();
                
                cout << "\n    Would you like seat recommendations? (1=Yes/0=No): ";
                int wantRec;
                cin >> wantRec;
                
                if (wantRec == 1) {
                    int groupSize;
                    cout << "  Group size: ";
                    cin >> groupSize;
                    if (groupSize > 0 && groupSize <= 10) {
                        halls[hall]->displayRecommendations(groupSize);
                    }
                }

                cout << "\n  Row (0-7): ";
                cin >> row;
                cout << "  Col (0-9): ";
                cin >> col;

                if (halls[hall]->book(row, col)) {
                    if (m->showtimes.empty()) {
                        printError("No showtimes available!");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }

                    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                    cout << "│  Available Showtimes:                                          │\n";
                    cout << "└────────────────────────────────────────────────────────────────┘\n";
                    for (size_t i = 0; i < m->showtimes.size(); i++) {
                        cout << "  " << (i + 1) << ". " << m->showtimes[i] << "\n";
                    }
                    cout << "\n  Select showtime (1-" << m->showtimes.size() << "): ";
                    int showtimeChoice;
                    cin >> showtimeChoice;

                    if (showtimeChoice < 1 || showtimeChoice > (int)m->showtimes.size()) {
                        printError("Invalid showtime selection!");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }
                    string selectedShowtime = m->showtimes[showtimeChoice - 1];

                    float price = calculateDynamicPrice(m->basePrice, selectedShowtime, 
                                                       m->bookingCount, row, col);
                    
                    displayPricingBreakdown(m->basePrice, selectedShowtime, 
                                          m->bookingCount, row, col);

                    cout << "\n  Payment Methods:\n";
                    cout << "    (1) Cash\n";
                    cout << "    (2) Card\n";
                    cout << "    (3) Wallet\n\n";
                    cout << "  Select payment method: ";
                    int paymentChoice;
                    cin >> paymentChoice;

                    string paymentMethod;
                    if (paymentChoice == 1) paymentMethod = "Cash";
                    else if (paymentChoice == 2) paymentMethod = "Card";
                    else if (paymentChoice == 3) paymentMethod = "Wallet";
                    else {
                        printError("Invalid payment method!");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }

                    Payment payment(paymentMethod, price);
                    if (!payment.process()) {
                        printError("Payment failed! Booking cancelled.");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }

                    Booking b(IDManager::getNextBookingID(), 0, name, movieID, hall + 1, row, col, false, selectedShowtime);
                    b.payment = payment;

                    normalQ.enqueue(b);
                    movies.incBooking(movieID);

                    b.generateTicket(m->title);

                    FileManager::saveBookings(normalQ, vipQ);
                    FileManager::saveMovies(movies);
                    FileManager::saveHallSeats(halls, 5);

                    printSuccess("Booking confirmed!");
                } else {
                    printWarning("Seat unavailable. Please choose another seat.");
                }
                pause();
            }
            else if (ch == 4) {
                 
                printSection("CANCEL BOOKING");

                int bookingID;
                cout << "  Enter Your Booking ID: ";
                cin >> bookingID;

                Booking* b = normalQ.findBooking(bookingID);
                if (b) {
                    if (b->cancelled) {
                        printError("This booking is already cancelled!");
                        pause();
                        continue;
                    }

                    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                    cout << "│  BOOKING DETAILS                                               │\n";
                    cout << "└────────────────────────────────────────────────────────────────┘\n";
                    b->display();

                    cout << "\n  ⚠️  WARNING: This action cannot be undone!\n";
                    cout << "  Confirm cancellation? (1=Yes/0=No): ";
                    int confirm;
                    cin >> confirm;

                    if (confirm == 1) {
                        normalQ.cancelBooking(bookingID);
                        halls[b->hallNum - 1]->freeSeat(b->seatRow, b->seatCol);
                        movies.decBooking(b->movieID);

                        if (b->customerID > 0) {
                            Member* m = members.search(b->customerID);
                            if (m && m->bookingHistory > 0) {
                                m->bookingHistory--;
                                FileManager::saveMembers(members);
                            }
                        }

                        float refund = b->payment.amount;

                        FileManager::saveBookings(normalQ, vipQ);
                        FileManager::saveMovies(movies);
                        FileManager::saveHallSeats(halls, 5);

                         
                        printBanner("BOOKING CANCELLED");
                        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                        cout << "│  CANCELLATION DETAILS                                          │\n";
                        cout << "├────────────────────────────────────────────────────────────────┤\n";
                        cout << "│  Booking ID:     " << left << setw(46) << bookingID << "│\n";
                        cout << "│  Refund Amount:  $" << left << setw(45) << fixed << setprecision(2) << refund << "│\n";
                        cout << "│  Refund Method:  " << left << setw(46) << b->payment.method << "│\n";
                        cout << "│  Status:         " << left << setw(46) << "Processed" << "│\n";
                        cout << "└────────────────────────────────────────────────────────────────┘\n";
                        cout << "\n  Your refund will be processed within 3-5 business days.\n";
                        cout << "  Thank you for using our service!\n";
                    } else {
                        printWarning("Cancellation aborted.");
                    }
                    pause();
                    continue;
                }

                printError("Booking ID not found! Please check and try again.");
                cout << "\n  Tips:\n";
                cout << "    • Make sure you entered the correct Booking ID\n";
                cout << "    • Booking ID is shown on your ticket\n";
                cout << "    • Contact staff if you need assistance\n";
                pause();
            }
            else if (ch == 5) {
                 
                printSection("CUSTOMER FEEDBACK");

                string comm;
                int rating;

                cout << "  Rating (1-5): ";
                cin >> rating;
                if (!validateInput(1, 5, rating)) {
                    pause();
                    continue;
                }
                cin.ignore();
                cout << "  Comment: ";
                getline(cin, comm);

                feedback.add(Feedback(IDManager::getNextFeedbackID(), "Customer", rating, comm));
                printSuccess("Thank you for your feedback!");
                FileManager::saveFeedbacks(feedback);
                pause();
            }
        }
    }

    void memberMenu() {
        while (true) {
             
            printBanner("MEMBER PANEL");
            cout << "\n  Welcome, " << currentMember->name << "!\n";
            cout << "  Membership: " << currentMember->type << " | Discount: "
                 << (int)(currentMember->discount * 100) << "%\n";
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║  [1]  View Movies & Showtimes                                  ║\n";
            cout << "║  [2]  View Seat Map                                            ║\n";
            cout << "║  [3]  Book Ticket                                              ║\n";
            cout << "║  [4]  View Membership Benefits                                 ║\n";
            cout << "║  [5]  Renew Membership                                         ║\n";
            cout << "║  [6]  View Booking History                                     ║\n";
            cout << "║  [7]  Cancel My Booking                                        ║\n";
            cout << "║  [8]  Give Feedback                                            ║\n";
            cout << "║  [0]  Logout                                                   ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";

            int ch;
            cin >> ch;
            if (!validateInput(0, 8, ch)) {
                pause();
                continue;
            }

            if (ch == 0) {
                printSuccess("Logged out successfully!");
                pause();
                break;
            }

            if (ch == 1) {
                 
                movies.displayAll();
                pause();
            }
            else if (ch == 2) {
                int hall;
                cout << "\n  Hall (1-5): ";
                cin >> hall;
                if (validateInput(1, 5, hall)) {
                     
                    halls[hall - 1]->display();
                }
                pause();
            }
            else if (ch == 3) {
                 
                printSection("VIP PRIORITY BOOKING");

                int movieID, hall, row, col;

                cout << "  Movie ID: ";
                cin >> movieID;

                Movie* m = movies.searchMovie(movieID);
                if (!m) {
                    printError("Movie not found!");
                    pause();
                    continue;
                }

                cout << "  Hall (1-5): ";
                cin >> hall;
                if (!validateInput(1, 5, hall)) {
                    pause();
                    continue;
                }
                hall--;

                halls[hall]->display();
                
                cout << "\n    Would you like seat recommendations? (1=Yes/0=No): ";
                int wantRec;
                cin >> wantRec;
                
                if (wantRec == 1) {
                    int groupSize;
                    cout << "  Group size: ";
                    cin >> groupSize;
                    if (groupSize > 0 && groupSize <= 10) {
                        halls[hall]->displayRecommendations(groupSize);
                    }
                }

                cout << "\n  Row (0-7): ";
                cin >> row;
                cout << "  Col (0-9): ";
                cin >> col;

                if (halls[hall]->book(row, col)) {
                    if (m->showtimes.empty()) {
                        printError("No showtimes available!");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }

                    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                    cout << "│  Available Showtimes:                                          │\n";
                    cout << "└────────────────────────────────────────────────────────────────┘\n";
                    for (size_t i = 0; i < m->showtimes.size(); i++) {
                        cout << "  " << (i + 1) << ". " << m->showtimes[i] << "\n";
                    }
                    cout << "\n  Select showtime (1-" << m->showtimes.size() << "): ";
                    int showtimeChoice;
                    cin >> showtimeChoice;

                    if (showtimeChoice < 1 || showtimeChoice > (int)m->showtimes.size()) {
                        printError("Invalid showtime selection!");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }
                    string selectedShowtime = m->showtimes[showtimeChoice - 1];

                    float price = calculateDynamicPrice(m->basePrice, selectedShowtime, 
                                                       m->bookingCount, row, col,
                                                       currentMember->discount);
                    
                    displayPricingBreakdown(m->basePrice, selectedShowtime, 
                                          m->bookingCount, row, col,
                                          currentMember->discount);

                    cout << "\n  Payment Methods:\n";
                    cout << "    (1) Cash\n";
                    cout << "    (2) Card\n";
                    cout << "    (3) Wallet\n\n";
                    cout << "  Select payment method: ";
                    int paymentChoice;
                    cin >> paymentChoice;

                    string paymentMethod;
                    if (paymentChoice == 1) paymentMethod = "Cash";
                    else if (paymentChoice == 2) paymentMethod = "Card";
                    else if (paymentChoice == 3) paymentMethod = "Wallet";
                    else {
                        printError("Invalid payment method!");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }

                    Payment payment(paymentMethod, price);
                    if (!payment.process()) {
                        printError("Payment failed! Booking cancelled.");
                        halls[hall]->freeSeat(row, col);
                        pause();
                        continue;
                    }

                    int priority = 40;
                    if (currentMember->type == "VIP") priority = 100;
                    else if (currentMember->type == "Platinum") priority = 80;
                    else if (currentMember->type == "Gold") priority = 60;

                    Booking b(IDManager::getNextVIPBookingID(), currentMember->memberID, currentMember->name,
                            movieID, hall + 1, row, col, true, selectedShowtime);
                    b.payment = payment;

                    vipQ.insert(VIPBooking(b, priority));
                    movies.incBooking(movieID);
                    currentMember->bookingHistory++;

                    b.generateTicket(m->title);

                    FileManager::saveBookings(normalQ, vipQ);
                    FileManager::saveMovies(movies);
                    FileManager::saveMembers(members);
                    FileManager::saveHallSeats(halls, 5);

                    printSuccess("VIP Booking confirmed!");
                    cout << "\n  [★] Discount Applied: " << (int)(currentMember->discount * 100) << "%\n";
                }
                pause();
            }
            else if (ch == 4) {
                 
                printSection("MEMBERSHIP BENEFITS");
                currentMember->display();
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  BENEFITS:                                                     │\n";
                cout << "│    • Priority Booking                                          │\n";
                cout << "│    • Discount on All Bookings                                  │\n";
                cout << "│    • Extended Booking Window                                   │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                pause();
            } else if (ch == 5) {
                 
                printSection("RENEW MEMBERSHIP");
                cout << "\n  Current Expiry: " << currentMember->expiry.toString() << "\n";

                if (currentMember->expiry.isExpired()) {
                    printWarning("Your membership has expired!");
                }

                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  Renewal Options:                                              │\n";
                cout << "│    (1)  6 Months Extension                                     │\n";
                cout << "│    (2)  12 Months Extension                                    │\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                cout << "  Choice: ";

                int renew;
                cin >> renew;
                if (renew == 1) {
                    currentMember->expiry.month += 6;
                    printSuccess("Membership extended by 6 months!");
                } else if (renew == 2) {
                    currentMember->expiry.month += 12;
                    printSuccess("Membership extended by 12 months!");
                }

                while (currentMember->expiry.month > 12) {
                    currentMember->expiry.month -= 12;
                    currentMember->expiry.year++;
                }

                cout << "\n  New Expiry: " << currentMember->expiry.toString() << "\n";
                FileManager::saveMembers(members);
                pause();
            } else if (ch == 6) {
                 
                printSection("BOOKING HISTORY");
                cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                cout << "│  Total Bookings: " << left << setw(44) << currentMember->bookingHistory << "│\n";
                cout << "│  Member Since:   " << left << setw(44) << (currentMember->expiry.year - 1) << "│\n";
                cout << "└────────────────────────────────────────────────────────────────┘\n";
                pause();
            }
            else if (ch == 7) {
                 
                printSection("CANCEL BOOKING");

                int bookingID;
                cout << "  Enter Your Booking ID: ";
                cin >> bookingID;

                VIPBooking* vb = vipQ.findBooking(bookingID);
                if (vb) {
                    if (vb->b.cancelled) {
                        printError("This booking is already cancelled!");
                        pause();
                        continue;
                    }

                    cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                    cout << "│  BOOKING DETAILS                                               │\n";
                    cout << "└────────────────────────────────────────────────────────────────┘\n";
                    vb->b.display();

                    cout << "\n     WARNING: This action cannot be undone!\n";
                    cout << "  Confirm cancellation? (1=Yes/0=No): ";
                    int confirm;
                    cin >> confirm;

                    if (confirm == 1) {
                        vipQ.cancelBooking(bookingID);
                        halls[vb->b.hallNum - 1]->freeSeat(vb->b.seatRow, vb->b.seatCol);
                        movies.decBooking(vb->b.movieID);

                        if (currentMember->bookingHistory > 0) {
                            currentMember->bookingHistory--;
                        }

                        float refund = vb->b.payment.amount;

                        FileManager::saveBookings(normalQ, vipQ);
                        FileManager::saveMovies(movies);
                        FileManager::saveMembers(members);
                        FileManager::saveHallSeats(halls, 5);

                         
                        printBanner("BOOKING CANCELLED");
                        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
                        cout << "│  CANCELLATION DETAILS                                          │\n";
                        cout << "├────────────────────────────────────────────────────────────────┤\n";
                        cout << "│  Booking ID:     " << left << setw(44) << bookingID << "│\n";
                        cout << "│  Refund Amount:  $" << left << setw(43) << fixed << setprecision(2) << refund << "│\n";
                        cout << "│  Refund Method:  " << left << setw(44) << vb->b.payment.method << "│\n";
                        cout << "│  Status:         " << left << setw(44) << "Processed" << "│\n";
                        cout << "└────────────────────────────────────────────────────────────────┘\n";
                        cout << "\n  Your refund will be processed within 3-5 business days.\n";
                        cout << "  Thank you for using our service!\n";
                    } else {
                        printWarning("Cancellation aborted.");
                    }
                    pause();
                    continue;
                }

                printError("Booking ID not found! Please check and try again.");
                cout << "\n  Tips:\n";
                cout << "    • Make sure you entered the correct Booking ID\n";
                cout << "    • Booking ID is shown on your ticket\n";
                cout << "    • Contact staff if you need assistance\n";
                pause();
            }
            else if (ch == 8) {
                 
                printSection("MEMBER FEEDBACK");

                string comm;
                int rating;

                cout << "  Rating (1-5): ";
                cin >> rating;
                if (!validateInput(1, 5, rating)) {
                    pause();
                    continue;
                }
                cin.ignore();
                cout << "  Comment: ";
                getline(cin, comm);

                feedback.add(Feedback(IDManager::getNextFeedbackID(), currentMember->name, rating, comm));
                printSuccess("Thank you for your feedback!");
                FileManager::saveFeedbacks(feedback);
                pause();
            }
        }
    }

    void memberSignUp() {
        printSection("MEMBER REGISTRATION");

        cout << "\n  Welcome! Let's create your membership account.\n";
        cout << "  ──────────────────────────────────────────────\n\n";

        string name;
        cout << "  Enter your full name: ";
        cin.ignore();
        getline(cin, name);
        name = trim(name);

        if (name.empty()) {
            printError("Name cannot be empty!");
            pause();
            return;
        }

        string pin;
        cout << "  Create a 4-digit PIN: ";
        cin >> pin;

        if (pin.length() != 4) {
            printError("PIN must be exactly 4 digits!");
            pause();
            return;
        }

        for (char c : pin) {
            if (!isdigit(c)) {
                printError("PIN must contain only numbers!");
                pause();
                return;
            }
        }

        cout << "\n  ┌────────────────────────────────────────────────────────┐\n";
        cout << "  │  SELECT MEMBERSHIP TIER                                │\n";
        cout << "  ├────────────────────────────────────────────────────────┤\n";
        cout << "  │  (1) Silver   - $50/year  (5% discount)                │\n";
        cout << "  │  (2) Gold     - $100/year (10% discount)               │\n";
        cout << "  │  (3) Platinum - $200/year (20% discount)               │\n";
        cout << "  │  (4) VIP      - $500/year (30% discount + Priority)    │\n";
        cout << "  └────────────────────────────────────────────────────────┘\n";
        cout << "\n  Enter tier choice (1-4): ";

        int tierChoice;
        cin >> tierChoice;

        if (!validateInput(1, 4, tierChoice)) {
            pause();
            return;
        }

        string tier;
        switch (tierChoice) {
            case 1: tier = "Silver"; break;
            case 2: tier = "Gold"; break;
            case 3: tier = "Platinum"; break;
            case 4: tier = "VIP"; break;
        }

        time_t now = time(0);
        tm* ltm = localtime(&now);
        Date expiryDate(ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year + 1);

        int newID = IDManager::getNextMemberID();

        Member newMember(newID, name, pin, tier, expiryDate);

        members.insert(newMember);

        FileManager::saveMembers(members);

        printSuccess("Membership granted successfully!");
        cout << "\n  ╔════════════════════════════════════════════════════════════╗\n";
        cout << "  ║              YOUR MEMBERSHIP DETAILS                       ║\n";
        cout << "  ╠════════════════════════════════════════════════════════════╣\n";
        cout << "  ║  Member ID:    " << left << setw(43) << newID << "║\n";
        cout << "  ║  Name:         " << left << setw(43) << name << "║\n";
        cout << "  ║  PIN:          " << left << setw(43) << pin << "║\n";
        cout << "  ║  Tier:         " << left << setw(43) << tier << "║\n";
        cout << "  ║  Valid Until:  " << left << setw(43) << expiryDate.toString() << "║\n";
        cout << "  ╚════════════════════════════════════════════════════════════╝\n";
        cout << "\n  ⓘ Please save your Member ID and PIN for future logins.\n";

        pause();
    }

    public:

    CustomerPanel(AVLTree& m, HashTable& mb, BookingQueue& nq, MaxHeap& vq, FeedbackList& f)
    : movies(m), members(mb), normalQ(nq), vipQ(vq), feedback(f), currentMember(nullptr) {
        for (int i = 0; i < 5; i++) halls[i] = new SeatMatrix(i + 1);
        FileManager::loadHallSeats(halls, 5);
    }

    ~CustomerPanel() {
        for (int i = 0; i < 5; i++) delete halls[i];
    }

    void menu() {
        while (true) {
             
            printBanner("CUSTOMER PORTAL");
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║  [1]  Normal Customer                                          ║\n";
            cout << "║  [2]  Member                                                   ║\n";
            cout << "║  [3]  Not a Member? SignUp                                     ║\n";
            cout << "║  [0]  Back                                                     ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";

            int ch;
            cin >> ch;
            if (!validateInput(0, 3, ch)) {
                pause();
                continue;
            }

            if (ch == 0) break;

            if (ch == 1) {
                normalCustomerMenu();
            } else if (ch == 2) {
                printSection("MEMBER LOGIN");

                int id;
                string pin;
                cout << "  Member ID: ";
                cin >> id;
                cout << "  PIN: ";
                cin >> pin;

                Member* m = members.search(id);
                if (m && m->pin == pin) {
                    if (m->expiry.isExpired()) {
                        printWarning("Your membership has expired! Please renew.");
                        pause();
                        continue;
                    }
                    currentMember = m;
                    printSuccess("Member authentication successful!");
                    pause();
                    memberMenu();
                } else {
                    printError("Invalid credentials!");
                    pause();
                }
            }
            else if (ch == 3) {
                memberSignUp();
            }
        }
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// CINEMA SYSTEM
// ═══════════════════════════════════════════════════════════════════════════

class CinemaSystem {

    private:

    AVLTree movies;
    HashTable members;
    StaffHashTable staff;
    BookingQueue normalQueue;
    MaxHeap vipQueue;
    FeedbackList feedbacks;

    AdminPanel* admin;
    StaffPanel* staffPanel;
    CustomerPanel* customerPanel;

    string adminUsername, adminPassword;

    void initializeSampleData() {
        Movie m1(10001, "Inception", "Sci-Fi", 148, 8.8f);
        m1.addShowtime("10:00");
        m1.addShowtime("14:00");
        m1.addShowtime("18:00");
        movies.addMovie(m1);

        Movie m2(10002, "The Dark Knight", "Action", 152, 9.0f);
        m2.addShowtime("11:00");
        m2.addShowtime("15:30");
        m2.addShowtime("20:00");
        movies.addMovie(m2);

        Movie m3(10003, "Interstellar", "Sci-Fi", 169, 8.6f);
        m3.addShowtime("12:00");
        m3.addShowtime("17:00");
        m3.addShowtime("21:30");
        movies.addMovie(m3);

        Movie m4(10004, "Parasite", "Thriller", 132, 8.5f);
        m4.addShowtime("13:00");
        m4.addShowtime("16:00");
        m4.addShowtime("19:30");
        movies.addMovie(m4);

        Movie m5(10005, "Avengers: Endgame", "Action", 181, 8.4f);
        m5.addShowtime("10:30");
        m5.addShowtime("14:30");
        m5.addShowtime("19:00");
        movies.addMovie(m5);

        staff.insert(Staff(10001, "john", "staff123", "John Smith", 3500.0));
        staff.insert(Staff(10002, "sarah", "staff456", "Sarah Johnson", 3800.0));
        staff.insert(Staff(10003, "mike", "staff789", "Mike Davis", 3200.0));

        members.insert(Member(10001, "Alice Cooper", "1234", "VIP", Date(31, 12, 2025)));
        members.insert(Member(10002, "Bob Wilson", "5678", "Platinum", Date(30, 6, 2025)));
        members.insert(Member(10003, "Charlie Brown", "9012", "Gold", Date(15, 9, 2025)));
        members.insert(Member(10004, "Diana Prince", "3456", "Silver", Date(20, 8, 2025)));
    }
    void loadAllData() {
        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  Loading Cinema Management System...                           │\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n\n";

        FileManager::loadAdminCredentials(adminUsername, adminPassword);
        cout << "  [✓] Admin credentials loaded.\n";

        bool moviesLoaded = FileManager::loadMovies(movies);
        bool membersLoaded = FileManager::loadMembers(members);
        bool staffLoaded = FileManager::loadStaff(staff);
        FileManager::loadBookings(normalQueue, vipQueue);
        FileManager::loadFeedbacks(feedbacks);


        if (!moviesLoaded && !membersLoaded && !staffLoaded) {
            printWarning("Some data files missing. Initializing sample data...");
            initializeSampleData();
        }

        IDManager::initializeFromData(movies, normalQueue, vipQueue, feedbacks, members, staff);
        cout << "\n  [✓] System initialized successfully!\n";
        pause();
    }

    void saveAllData() {
        cout << "\n   Saving all data...\n";
        FileManager::saveMovies(movies);
        FileManager::saveMembers(members);
        FileManager::saveStaff(staff);
        FileManager::saveBookings(normalQueue, vipQueue);
        FileManager::saveFeedbacks(feedbacks);
        FileManager::saveAdminCredentials(adminUsername, adminPassword);
        cout << "  [✓] All data saved successfully!\n";
    }

    public:

    CinemaSystem() {
        srand(time(0));
        loadAllData();

        admin = new AdminPanel(adminUsername, adminPassword, movies, members, staff,
                                       normalQueue, vipQueue, feedbacks);
        staffPanel = new StaffPanel(movies, normalQueue, vipQueue, feedbacks);
        customerPanel = new CustomerPanel(movies, members, normalQueue, vipQueue, feedbacks);
    }

    ~CinemaSystem() {
        saveAllData();
        delete admin;
        delete staffPanel;
        delete customerPanel;
    }

    void displayMainMenu() {
        cout << "\n   ╔═══════════════════════════════════════════════════════════════╗\n";
        cout << "   ║                                                               ║\n";
        cout << "   ║                🔴  CINEMA MANAGEMENT SYSTEM  🔴                 ║\n";
        cout << "   ║                                                               ║\n";
        cout << "   ╚═══════════════════════════════════════════════════════════════╝\n";
        cout << "\n   ┌───────────────────────────────────────────────────────────────┐\n";
        cout << "   │  <1> Admin                                                    │\n";
        cout << "   │  <2> Staff                                                    │\n";
        cout << "   │  <3> Customer                                                 │\n";
        cout << "   │  <4> View System Statistics                                   │\n";
        cout << "   │  <0> Exit System                                              │\n";
        cout << "   └───────────────────────────────────────────────────────────────┘\n";
        cout << "\n   Enter your choice: ";
    }

    void showStatistics() {
         
        printBanner("SYSTEM STATISTICS");

        int totalBookings = 0;
        int activeBookings = 0;
        int cancelledBookings = 0;

        vector<Booking> normalBookings = normalQueue.getAllBookings();
        for (const auto& b : normalBookings) {
            totalBookings++;
            if (b.cancelled) cancelledBookings++;
            else activeBookings++;
        }

        vector<VIPBooking> vipBookings = vipQueue.getAllVIPBookings();
        int totalVIPBookings = vipBookings.size();
        for (const auto& vb : vipBookings) {
            totalBookings++;
            if (vb.b.cancelled) cancelledBookings++;
            else activeBookings++;
        }

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  DATABASE STATUS                                               │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Total Movies:       " << left << setw(40) << movies.getCount() << "  │\n";
        cout << "│  Total Members:      " << left << setw(40) << members.getCount() << "  │\n";
        cout << "│  Total Staff:        " << left << setw(40) << staff.getCount() << "  │\n";
        cout << "│  Total Bookings:     " << left << setw(40) << totalBookings << "  │\n";
        cout << "│  Active Bookings:    " << left << setw(40) << activeBookings << "  │\n";
        cout << "│  Cancelled Bookings: " << left << setw(40) << cancelledBookings << "  │\n";
        cout << "│  VIP Bookings:       " << left << setw(40) << totalVIPBookings << "  │\n";
        cout << "│  Customer Feedback:  " << left << setw(40) << feedbacks.getCount() << "  │\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";

        cout << "\n┌────────────────────────────────────────────────────────────────┐\n";
        cout << "│  SYSTEM HEALTH                                                 │\n";
        cout << "├────────────────────────────────────────────────────────────────┤\n";
        cout << "│  Status:       ✓ Online                                        │\n";
        cout << "│  Database:     ✓ Connected                                     │\n";
        cout << "│  File System:  ✓ Operational                                   │\n";
        cout << "└────────────────────────────────────────────────────────────────┘\n";

        pause();
    }

    void run() {
        while (true) {
             
            displayMainMenu();

            int choice;
            cin >> choice;

            if (!validateInput(0, 4, choice)) {
                pause();
                continue;
            }

            if (choice == 0) {

                printBanner("THANK YOU!");

                cout << "\n  Exiting...\n";
                saveAllData();
                cout << "\n  System shutdown complete. Goodbye!\n\n";
                break;
            }

            if (choice == 1) {
                 
                printSection("ADMIN LOGIN");

                string u, p;
                cout << "  Username: ";
                cin >> u;
                cout << "  Password: ";
                cin >> p;

                if (admin->login(u, p)) {
                    printSuccess("Admin authentication successful!");
                    pause();
                    admin->menu();
                } else {
                    printError("Invalid admin credentials!");
                    pause();
                }

            } else if (choice == 2) {
                 
                printSection("STAFF LOGIN");

                string u, p;
                cout << "  Username: ";
                cin >> u;
                cout << "  Password: ";
                cin >> p;

                Staff* s = staff.search(u, p);
                if (s) {
                    printSuccess("Staff authentication successful!");
                    pause();
                    staffPanel->setStaff(s);
                    staffPanel->menu();
                } else {
                    printError("Invalid staff credentials!");
                    pause();
                }

            } else if (choice == 3) {
                customerPanel->menu();

            } else if (choice == 4) {
                showStatistics();
            }
        }
    }
};


// ═══════════════════════════════════════════════════════════════════════════
// MAIN FUNCTION
// ═══════════════════════════════════════════════════════════════════════════

int main() {
    try {
        CinemaSystem system;
        system.run();
    } catch (const exception& e) {
        cerr << "\n[CRITICAL ERROR] " << e.what() << "\n";
        return 1;
    }
    return 0;
}
