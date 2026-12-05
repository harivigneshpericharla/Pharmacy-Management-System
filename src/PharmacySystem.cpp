#include "../include/PharmacySystem.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <ctime>

using namespace std;

// ============================================================
// CONSTRUCTOR
// ============================================================
PharmacySystem::PharmacySystem() {
    nextMedicineId      = 1;
    nextCustomerId      = 1;
    nextSaleId          = 1001;
    nextPrescriptionId  = 1;
    loadData();
}

// ============================================================
// DATA LOADING
// ============================================================
void PharmacySystem::loadData() {
    loadMedicines();
    loadCustomers();
    loadSales();
}

void PharmacySystem::loadMedicines() {
    ifstream file(medicineFile);
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string field;
        int id, quantity;
        string name, category, manufacturer, expiry;
        double price;

        getline(ss, field, '|'); id = stoi(field);
        getline(ss, name, '|');
        getline(ss, category, '|');
        getline(ss, manufacturer, '|');
        getline(ss, field, '|'); price = stod(field);
        getline(ss, field, '|'); quantity = stoi(field);
        getline(ss, expiry, '|');

        Medicine m(id, name, category, manufacturer, price, quantity, expiry);
        medicineIndexById[id] = (int)medicines.size();
        medicines.push_back(m);
        expiryAlertQueue.push(m);

        if (id >= nextMedicineId) nextMedicineId = id + 1;
    }
    file.close();
}

void PharmacySystem::loadCustomers() {
    ifstream file(customerFile);
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string field, name, phone, email;
        int id;

        getline(ss, field, '|'); id = stoi(field);
        getline(ss, name, '|');
        getline(ss, phone, '|');
        getline(ss, email, '|');

        Customer c(id, name, phone, email);
        customerIndexById[id] = (int)customers.size();
        customers.push_back(c);

        if (id >= nextCustomerId) nextCustomerId = id + 1;
    }
    file.close();
}

void PharmacySystem::loadSales() {
    ifstream file(saleFile);
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string field;
        int saleId, customerId;
        vector<int> medIds, qtys;
        double total;
        string date, status;

        getline(ss, field, '|'); saleId = stoi(field);
        getline(ss, field, '|'); customerId = stoi(field);

        string idsStr; getline(ss, idsStr, '|');
        stringstream ids(idsStr);
        string tok;
        while (getline(ids, tok, ',')) if (!tok.empty()) medIds.push_back(stoi(tok));

        string qtyStr; getline(ss, qtyStr, '|');
        stringstream qtysStream(qtyStr);
        while (getline(qtysStream, tok, ',')) if (!tok.empty()) qtys.push_back(stoi(tok));

        getline(ss, field, '|'); total = stod(field);
        getline(ss, date, '|');
        getline(ss, status, '|');

        Sale s(saleId, customerId, medIds, qtys, total, date, status);
        sales.push_back(s);

        if (saleId >= nextSaleId) nextSaleId = saleId + 1;
    }
    file.close();
}

// ============================================================
// SAVE
// ============================================================
void PharmacySystem::saveData() {
    ofstream mf(medicineFile);
    for (const Medicine& m : medicines) mf << m.toFileString() << endl;
    mf.close();

    ofstream cf(customerFile);
    for (const Customer& c : customers) cf << c.toFileString() << endl;
    cf.close();

    ofstream sf(saleFile);
    for (const Sale& s : sales) sf << s.toFileString() << endl;
    sf.close();
}

// ============================================================
// LOOKUPS (HashMap)
// ============================================================
Medicine* PharmacySystem::findMedicineById(int id) {
    auto it = medicineIndexById.find(id);
    if (it == medicineIndexById.end()) return nullptr;
    return &medicines[it->second];
}

Customer* PharmacySystem::findCustomerById(int id) {
    auto it = customerIndexById.find(id);
    if (it == customerIndexById.end()) return nullptr;
    return &customers[it->second];
}

Sale* PharmacySystem::findSaleById(int id) {
    for (Sale& s : sales) if (s.getSaleId() == id) return &s;
    return nullptr;
}

// ============================================================
// DSA: BINARY SEARCH
// ============================================================
int PharmacySystem::binarySearchMedicineByName(const string& name) const {
    vector<pair<string, int>> sorted;
    for (int i = 0; i < (int)medicines.size(); i++) {
        string n = medicines[i].getName();
        transform(n.begin(), n.end(), n.begin(), ::tolower);
        sorted.push_back({n, i});
    }
    sort(sorted.begin(), sorted.end());

    string target = name;
    transform(target.begin(), target.end(), target.begin(), ::tolower);

    int lo = 0, hi = (int)sorted.size() - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (sorted[mid].first == target) return sorted[mid].second;
        if (sorted[mid].first < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

// ============================================================
// MEDICINE MANAGEMENT
// ============================================================
void PharmacySystem::addMedicine() {
    string name, category, manufacturer, expiry;
    double price;
    int quantity;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n========= ADD MEDICINE ==========\n";
    cout << "Enter name: "; getline(cin, name);
    cout << "Enter category: "; getline(cin, category);
    cout << "Enter manufacturer: "; getline(cin, manufacturer);
    cout << "Enter price: "; cin >> price;
    cout << "Enter quantity: "; cin >> quantity;
    cin.ignore();
    cout << "Enter expiry date (DD-MM-YYYY): "; getline(cin, expiry);

    Medicine m(nextMedicineId, name, category, manufacturer, price, quantity, expiry);
    medicineIndexById[nextMedicineId] = (int)medicines.size();
    medicines.push_back(m);
    expiryAlertQueue.push(m);

    cout << "\nMedicine added successfully! ID: " << nextMedicineId << endl;
    nextMedicineId++;
    saveData();
}

void PharmacySystem::viewMedicines() {
    cout << "\n========= AVAILABLE MEDICINES ==========\n";
    if (medicines.empty()) { cout << "No medicines in stock.\n"; return; }
    for (const Medicine& m : medicines) m.displayMedicine();
}

void PharmacySystem::searchMedicine() {
    if (medicines.empty()) { cout << "\nNo medicines available.\n"; return; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string name;
    cout << "\nEnter medicine name to search: ";
    getline(cin, name);

    // Try exact binary search first
    int idx = binarySearchMedicineByName(name);
    if (idx != -1) {
        cout << "\n[Exact match found via Binary Search]\n";
        medicines[idx].displayMedicine();
        return;
    }

    // Fallback: partial substring search
    bool found = false;
    string lowerSearch = name;
    transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);

    for (const Medicine& m : medicines) {
        string t = m.getName();
        transform(t.begin(), t.end(), t.begin(), ::tolower);
        if (t.find(lowerSearch) != string::npos) {
            m.displayMedicine();
            found = true;
        }
    }
    if (!found) cout << "\nMedicine not found.\n";
}

void PharmacySystem::updateStock() {
    if (medicines.empty()) { cout << "\nNo medicines available.\n"; return; }
    int id, qty;
    cout << "\nEnter Medicine ID: "; cin >> id;
    Medicine* m = findMedicineById(id);
    if (!m) { cout << "\nMedicine ID not found.\n"; return; }
    cout << "Current stock: " << m->getQuantity() << "\n";
    cout << "Enter units to add: "; cin >> qty;
    if (qty <= 0) { cout << "\nInvalid quantity.\n"; return; }
    m->setQuantity(m->getQuantity() + qty);
    cout << "\nStock updated. New stock: " << m->getQuantity() << endl;
    saveData();
}

void PharmacySystem::removeMedicine() {
    if (medicines.empty()) { cout << "\nNo medicines available.\n"; return; }
    int id;
    cout << "\nEnter Medicine ID to remove: "; cin >> id;

    auto it = remove_if(medicines.begin(), medicines.end(),
        [id](const Medicine& m) { return m.getMedicineId() == id; });

    if (it != medicines.end()) {
        medicines.erase(it, medicines.end());
        // rebuild index map
        medicineIndexById.clear();
        expiryAlertQueue = priority_queue<Medicine, vector<Medicine>, ExpiryCompare>();
        for (int i = 0; i < (int)medicines.size(); i++) {
            medicineIndexById[medicines[i].getMedicineId()] = i;
            expiryAlertQueue.push(medicines[i]);
        }
        cout << "\nMedicine removed.\n";
        saveData();
    } else {
        cout << "\nMedicine ID not found.\n";
    }
}

void PharmacySystem::checkExpiryAlerts() {
    cout << "\n========= EXPIRY ALERTS (min-heap) ==========\n";
    if (expiryAlertQueue.empty()) { cout << "No expiry data.\n"; return; }

    vector<Medicine> shown;
    priority_queue<Medicine, vector<Medicine>, ExpiryCompare> backup = expiryAlertQueue;
    int count = 0;
    while (!backup.empty() && count < 5) {
        Medicine m = backup.top(); backup.pop();
        if (m.isExpiringSoon()) {
            cout << "-> " << m.getName()
                 << " (ID: " << m.getMedicineId()
                 << ") expires on " << m.getExpiryDate() << "\n";
            count++;
        }
    }
    if (count == 0) cout << "No medicines expiring within 30 days.\n";
}

// ============================================================
// CUSTOMER MANAGEMENT
// ============================================================
void PharmacySystem::registerCustomer() {
    string name, phone, email;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n========= CUSTOMER REGISTRATION ==========\n";
    cout << "Enter name: "; getline(cin, name);
    cout << "Enter phone: "; getline(cin, phone);
    cout << "Enter email: "; getline(cin, email);

    Customer c(nextCustomerId, name, phone, email);
    customerIndexById[nextCustomerId] = (int)customers.size();
    customers.push_back(c);

    cout << "\nCustomer registered. ID: " << nextCustomerId << endl;
    nextCustomerId++;
    saveData();
}

void PharmacySystem::viewCustomers() {
    cout << "\n========= CUSTOMERS ==========\n";
    if (customers.empty()) { cout << "No customers registered.\n"; return; }
    for (const Customer& c : customers) c.displayCustomer();
}

// ============================================================
// SALES
// ============================================================
void PharmacySystem::sellMedicine() {
    if (medicines.empty()) { cout << "\nNo medicines available.\n"; return; }
    if (customers.empty()) { cout << "\nNo customers registered.\n"; return; }

    viewMedicines();
    viewCustomers();

    int customerId;
    cout << "\nEnter Customer ID: "; cin >> customerId;
    Customer* c = findCustomerById(customerId);
    if (!c) { cout << "\nInvalid Customer ID.\n"; return; }

    vector<int> medIds, qtys;
    double total = 0;
    char more = 'y';

    while (more == 'y' || more == 'Y') {
        int medId, qty;
        cout << "\nEnter Medicine ID: "; cin >> medId;
        Medicine* m = findMedicineById(medId);
        if (!m) { cout << "Invalid Medicine ID. Skipped.\n"; }
        else {
            cout << "Available: " << m->getQuantity() << ". Enter qty: ";
            cin >> qty;
            if (qty <= 0 || qty > m->getQuantity()) {
                cout << "Invalid or insufficient quantity.\n";
            } else {
                medIds.push_back(medId);
                qtys.push_back(qty);
                total += qty * m->getPrice();
                m->setQuantity(m->getQuantity() - qty);
            }
        }
        cout << "Add another? (y/n): "; cin >> more;
    }

    if (medIds.empty()) { cout << "\nNo items sold.\n"; return; }

    // date
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    stringstream ds;
    ds << setfill('0') << setw(2) << now->tm_mday << "-"
       << setw(2) << (now->tm_mon + 1) << "-"
       << (now->tm_year + 1900);
    string date = ds.str();

    Sale s(nextSaleId, customerId, medIds, qtys, total, date, "Completed");
    sales.push_back(s);

    cout << "\n=====================================\n";
    cout << " SALE COMPLETED\n";
    cout << " Sale ID     : " << nextSaleId << "\n";
    cout << " Customer    : " << c->getName() << "\n";
    cout << " Total       : Rs. " << fixed << setprecision(2) << total << "\n";
    cout << " Date        : " << date << "\n";
    cout << "=====================================\n";

    nextSaleId++;
    saveData();
}

void PharmacySystem::viewSales() {
    cout << "\n========= SALES ==========\n";
    if (sales.empty()) { cout << "No sales yet.\n"; return; }
    for (const Sale& s : sales) s.displaySale();
}

void PharmacySystem::returnSale() {
    int saleId;
    viewSales();
    cout << "\nEnter Sale ID to return: "; cin >> saleId;
    Sale* s = findSaleById(saleId);
    if (!s) { cout << "\nSale ID not found.\n"; return; }
    if (s->getStatus() == "Returned") { cout << "\nAlready returned.\n"; return; }

    // restore stock
    vector<int> ids = s->getMedicineIds();
    vector<int> qs  = s->getQuantities();
    for (size_t i = 0; i < ids.size(); i++) {
        Medicine* m = findMedicineById(ids[i]);
        if (m) m->setQuantity(m->getQuantity() + qs[i]);
    }
    s->returnSale();
    saveData();
    cout << "\nSale returned and stock restored.\n";
}

// ============================================================
// PRESCRIPTIONS (FIFO queue)
// ============================================================
void PharmacySystem::addPrescription() {
    if (customers.empty()) { cout << "\nNo customers registered.\n"; return; }
    viewCustomers();

    int customerId;
    string doctor, medName, instr;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\nEnter Customer ID: "; cin >> customerId;
    Customer* c = findCustomerById(customerId);
    if (!c) { cout << "\nInvalid Customer ID.\n"; return; }

    cin.ignore();
    cout << "Doctor name: "; getline(cin, doctor);
    cout << "Medicine prescribed: "; getline(cin, medName);
    cout << "Instructions: "; getline(cin, instr);

    Prescription p(nextPrescriptionId, customerId, doctor, medName, instr, "Pending");
    prescriptions.push_back(p);

    cout << "\nPrescription queued. ID: " << nextPrescriptionId << endl;
    nextPrescriptionId++;
}

void PharmacySystem::processNextPrescription() {
    if (prescriptions.empty()) { cout << "\nNo prescriptions in queue.\n"; return; }
    Prescription& p = prescriptions.front();
    if (p.getStatus() == "Pending") {
        p.displayPrescription();
        p.dispense();
        cout << "\nPrescription dispensed.\n";
    } else {
        cout << "\nNext in queue already dispensed. Removing...\n";
        prescriptions.erase(prescriptions.begin());
        processNextPrescription();
        return;
    }
    prescriptions.erase(prescriptions.begin());
}

void PharmacySystem::viewPendingPrescriptions() {
    cout << "\n========= PENDING PRESCRIPTIONS (FIFO) ==========\n";
    if (prescriptions.empty()) { cout << "Queue empty.\n"; return; }
    for (const Prescription& p : prescriptions) p.displayPrescription();
}

// ============================================================
// MENU
// ============================================================
void PharmacySystem::displayMainMenu() {
    cout << "\n\n";
    cout << "=============================================\n";
    cout << "   PHARMACY MANAGEMENT SYSTEM\n";
    cout << "=============================================\n";
    cout << "1.  Add Medicine\n";
    cout << "2.  View Medicines\n";
    cout << "3.  Search Medicine (binary + partial)\n";
    cout << "4.  Update Stock\n";
    cout << "5.  Remove Medicine\n";
    cout << "6.  Check Expiry Alerts\n";
    cout << "7.  Register Customer\n";
    cout << "8.  View Customers\n";
    cout << "9.  Sell Medicine\n";
    cout << "10. View Sales\n";
    cout << "11. Return Sale\n";
    cout << "12. Add Prescription\n";
    cout << "13. Process Next Prescription\n";
    cout << "14. View Pending Prescriptions\n";
    cout << "15. Exit\n";
    cout << "=============================================\n";
    cout << "Enter your choice: ";
}

void PharmacySystem::run() {
    int choice;
    do {
        displayMainMenu();
        cin >> choice;
        switch (choice) {
            case 1:  addMedicine(); break;
            case 2:  viewMedicines(); break;
            case 3:  searchMedicine(); break;
            case 4:  updateStock(); break;
            case 5:  removeMedicine(); break;
            case 6:  checkExpiryAlerts(); break;
            case 7:  registerCustomer(); break;
            case 8:  viewCustomers(); break;
            case 9:  sellMedicine(); break;
            case 10: viewSales(); break;
            case 11: returnSale(); break;
            case 12: addPrescription(); break;
            case 13: processNextPrescription(); break;
            case 14: viewPendingPrescriptions(); break;
            case 15: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid choice.\n";
        }
    } while (choice != 15);
}