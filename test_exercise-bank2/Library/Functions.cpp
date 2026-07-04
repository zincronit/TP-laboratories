#include "Functions.hpp"

void open_output_file(std::ofstream& fout, const char* filepath)
{
    fout.open(filepath);
    if (not fout.is_open())
    {
        std::cout << "Error opening file " << filepath << std::endl;
        std::exit(1);
    }
}

void open_input_file(std::ifstream& fin, const char* filepath)
{
    fin.open(filepath);
    if (not fin.is_open())
    {
        std::cout << "Error opening file " << filepath << std::endl;
        std::exit(1);
    }
}

void print_line(std::ofstream& fout, int width, char c)
{
    for (int i = 0; i < width; i++) fout.put(c);
    fout << std::endl;
}

void print_spaces(std::ofstream& fout, int extra, int width)
{
    for (int i = 0; i < width - extra; i++) fout.put(' ');
}

void print_text(std::ofstream& fout, const char* text, int width)
{
    fout << std::left << std::setw(width) << text;
}

char* read_string(std::ifstream& fin, char delimiter)
{
    char buffer[TEXT_LENGTH];
    char* string = nullptr;
    fin.getline(buffer, TEXT_LENGTH, delimiter);
    if (fin.eof()) return string;
    string = new char[std::strlen(buffer) + 1];
    std::strcpy(string, buffer);
    return string;
}

char* assign_string(const char* buffer)
{
    char* string = new char[strlen(buffer) + 1];
    std::strcpy(string, buffer);
    return string;
}

int read_int(std::ifstream& fin, bool read_character)
{
    int value;
    fin >> value;
    if (read_character) fin.get();
    return value;
}

double read_double(std::ifstream& fin, bool read_character)
{
    double value;
    fin >> value;
    if (read_character)fin.get();
    return value;
}

char read_char(std::ifstream& fin, bool read_character)
{
    char value;
    fin >> value;
    if (read_character) fin.get();
    return value;
}

void to_lower(char* string)
{
    for (int i = 0; string[i] != '\0'; i++)
    {
        if (string[i] >= 'A' and string[i] <= 'Z') string[i] += 32;
    }
}

void camel_case(char* string)
{
    bool flag = true;
    to_lower(string);
    for (int i = 0; string[i] != '\0'; i++)
    {
        if (flag)
        {
            string[i] -= 32;
            flag = false;
        }
        if (string[i] == ' ') flag = true;
    }
}

char* create_name(char* p_surname, char* m_surname, char* name)
{
    camel_case(p_surname);
    camel_case(m_surname);
    camel_case(name);
    char* new_name;
    char buffer[TEXT_LENGTH]{};
    std::strcpy(buffer, p_surname);
    std::strcat(buffer, "/");
    std::strcat(buffer, m_surname);
    std::strcat(buffer, "/");
    std::strcat(buffer, name);
    new_name = assign_string(buffer);
    return new_name;
}

void initialize_list(struct List& customers)
{
    customers.head = nullptr;
    customers.size = 0;
}

Customer assign_customer(struct Customer& c)
{
    Customer temp{};
    temp.dni = c.dni;
    temp.name = assign_string(c.name);
    temp.type = c.type;
    temp.accounts = nullptr;
    return temp;
}

void insert_sort(struct List& customers, Customer& c)
{
    Node* new_node;
    new_node = new Node;
    new_node->customer = assign_customer(c);
    new_node->next = nullptr;
    Node* curr = customers.head;
    Node* prev = nullptr;
    while (curr != nullptr)
    {
        if (curr->customer.dni >= c.dni) break;
        prev = curr;
        curr = curr->next;
    }
    new_node = curr;
    if (prev == nullptr) customers.head = new_node;
    else prev->next = new_node;
    customers.size++;
}

void read_data_customer_file(const char* filepath, struct List& customers)
{
    std::ifstream fin;
    open_input_file(fin, filepath);
    initialize_list(customers);
    int dni;
    char name[TEXT_LENGTH]{}, p_surname[TEXT_LENGTH]{}, m_surname[TEXT_LENGTH]{};
    while (true)
    {
        Customer c{};
        // 30594557,NICOLAS,ZUNIGA,RIVERO,E
        dni = read_int(fin, true);
        if (fin.eof()) break;
        fin.getline(name, TEXT_LENGTH, ',');
        fin.getline(p_surname, TEXT_LENGTH, ',');
        fin.getline(m_surname, TEXT_LENGTH, ',');
        c.type = read_char(fin, true);
        c.name = create_name(p_surname, m_surname, name);
        c.dni = dni;
        insert_sort(customers, c);
    }
    fin.close();
}

void print_title(std::ofstream& fout, const char* title)
{
    print_line(fout, LINE_WIDTH, '=');
    fout << std::right << std::setw((LINE_WIDTH + std::strlen(title)) / 2) << title << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void print_header(std::ofstream& fout)
{
    int width = LINE_WIDTH / COLUMNS;
    print_text(fout, "    DNI", width);
    print_text(fout, "NAME", width);
    print_text(fout, "CUSTOMER TYPE", width);
    print_text(fout, "ACCOUNTS COUNT", width);
    print_text(fout, "TOTAL BALANCE", width);
    print_text(fout, "ACTIVE ACCOUNTS", width);
    print_text(fout, "INACTIVE ACCOUNTS", width);
}

void print_information_customer(std::ofstream& fout, Node* curr)
{
    Customer& c = curr->customer;
    int width = LINE_WIDTH / COLUMNS;
    fout << "  " << std::setw(width);
    print_text(fout, c.name, width);
    fout << std::setw(width) << c.type
        << std::setw(width) << c.accounts_count
        << std::setw(width) << c.balance
        << std::setw(width) << c.active_account_count
        << c.inactive_account_count << std::endl;
    print_line(fout, LINE_WIDTH, '-');
}

void print_header2(std::ofstream& fout)
{
    int width = LINE_WIDTH / COLUMNS;
    print_text(fout, "ACCOUNT", width);
    print_text(fout, "INITIAL BALANCE", width);
    print_text(fout, "STATUS", width);
    print_text(fout, "DEPOSIT COUNT", width);
    print_text(fout, "WITHDRAWAL COUNT", width);
    print_text(fout, "TRANSACTION COUNT", width);
    print_text(fout, "FINAL ACCOUNTS", width);
    fout << std::endl;
    print_line(fout, LINE_WIDTH, '-');
}

void print_information_accounts(std::ofstream& fout, Account& a)
{
    int width = LINE_WIDTH / COLUMNS;
    fout << " " << std::setw(width) << a.account_id
        << std::setw(width) << a.init_balance;
    print_text(fout, a.status, width);
    fout << std::setw(width) << a.deposit_count
        << std::setw(width) << a.withdrawal_count
        << std::setw(width) << a.deposit_count + a.withdrawal_count
        << a.final_balance << std::endl;
}

void print_report(const char* filepath, struct List& customers, const char* title)
{
    std::ofstream fout;
    open_output_file(fout, filepath);
    // if (type== 1) print_title(fout, "INITIAL CUSTOMERS LIST");
    // else if (type== 2) print_title(fout, "INITIAL CUSTOMERS LIST AND ACCOUNTS");
    // else if (type == 3) print_title(fout, "INITIAL CUSTOMERS LIST, ACCOUNTS AND TRANSACTIONS");
    // else if (type == 4) print_title(fout, "COMPLETE CUSTOMERS LIST");
    // else if (type == 5) print_title(fout, "CUSTOMERS LIST WIDTH POSITIVE BALANCE");
    // else if (type == 6) print_title(fout, "CUSTOMERS LIST WIDTH NEGATIVE BALANCE");
    fout << std::fixed << std::setprecision(2);
    Node* curr = customers.head;
    while (curr)
    {
        print_header(fout);
        print_information_customer(fout, curr);
        for (int i = 0; i < curr->customer.accounts_count; i++)
        {
            print_header2(fout);
            print_information_accounts(fout, curr->customer.accounts[i]);
        }
        curr = curr->next;
    }
    fout.close();
}
