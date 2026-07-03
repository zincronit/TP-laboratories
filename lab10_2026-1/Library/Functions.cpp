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
    if (fin.eof()) return nullptr;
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
    if (read_character) fin.get();
    return value;
}

Time read_time(std::ifstream& fin, bool read_character)
{
    Time t;
    char c;
    fin >> t.hour >> c >> t.minute >> c >> t.second;
    t.total_sec = t.hour * 3600 + t.minute * 60 + t.second;
    if (read_character) fin.get();
    return t;
}

Date read_date(std::ifstream& fin, bool read_character)
{
    Date d;
    char c;
    fin >> d.day >> c >> d.month >> c >> d.year;
    d.format = d.year * 10000 + d.month * 100 + d.day;
    if (read_character) fin.get();
    return d;
}

Code read_code(std::ifstream& fin, bool read_character)
{
    Code c;
    char f;
    fin >> c.value1 >> f >> c.value2 >> f >> c.value3;
    if (read_character) fin.get();
    return c;
}

void print_date(std::ofstream& fout, Date d, int width)
{
    fout << std::right << std::setfill('0') << std::setw(2) << d.day << '/'
        << std::setw(2) << d.month << '/'
        << std::setw(4) << d.year << std::left << std::setfill(' ');
    print_spaces(fout, 10, width);
}

void print_time(std::ofstream& fout, Time t, int width)
{
    t.hour = t.total_sec / 3600;
    t.minute = t.total_sec % 3600 / 60;
    t.second = t.total_sec % 60;
    fout << std::right << std::setfill('0') << std::setw(2) << t.hour << ':'
        << std::setw(2) << t.minute << ':'
        << std::setw(2) << t.second << std::left << std::setfill(' ');
    print_spaces(fout, 8, width);
}

void print_code(std::ofstream& fout, Code c, int width)
{
    fout << c.value1 << '-' << c.value2 << '-' << c.value3;
    print_spaces(fout, 9, width);
}

void to_lower(char* string)
{
    for (int i = 0; string[i] != '\0'; i++)
    {
        if (string[i] >= 'A' && string[i] <= 'Z') string[i] += 32;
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

void initialize_list(struct List& list)
{
    list.head = nullptr;
    list.doctors_count = 0;
}

Doctor assign_doctor(Doctor& d)
{
    Doctor copy{};
    copy.code = d.code;
    copy.name = assign_string(d.name);
    copy.specialty = assign_string(d.specialty);
    copy.rate = d.rate;
    copy.attentions = nullptr;
    copy.attentions_count = d.attentions_count;
    copy.care_revenue = d.care_revenue;
    return copy;
}

void insert_sorted(struct List& list, struct Doctor& doctor)
{
    Node* new_node;
    new_node = new Node;
    new_node->doctor = assign_doctor(doctor);
    new_node->next = nullptr;
    Node* curr = list.head;
    Node* prev = nullptr;
    while (curr != nullptr)
    {
        if (std::strcmp(curr->doctor.name, doctor.name) > 0) break;
        prev = curr;
        curr = curr->next;
    }
    new_node->next = curr;
    if (prev == nullptr) list.head = new_node;
    else prev->next = new_node;
    list.doctors_count++;
}

void read_data_doctor_file(const char* filepath, struct List& list)
{
    std::ifstream fin;
    open_input_file(fin, filepath);
    initialize_list(list);
    int doctor_code;
    while (true)
    {
        Doctor d{};
        // 7727,CABRERA CANALES GUILLERMO EDRIC,159.62,Gastroenterologia
        doctor_code = read_int(fin, true);
        if (fin.eof()) break;
        d.name = read_string(fin, ',');
        d.rate = read_double(fin, true);
        d.specialty = read_string(fin, '\n');
        d.code = doctor_code;
        camel_case(d.name);
        insert_sorted(list, d);
    }
    fin.close();
}

void print_data_doctor(const char* filepath, struct List& list, bool complete)
{
    std::ofstream fout;
    open_output_file(fout, filepath);
    fout << "DATA DOCTORS" << std::endl;
    print_line(fout, 100, '=');
    int width = 100 / 4;
    print_text(fout, "CODE", width);
    print_text(fout, "NAME", width);
    print_text(fout, "RATE", width);
    print_text(fout, "SPECIALTY", width);
    fout << std::endl;
    print_line(fout, 100, '-');
    fout << std::fixed << std::setprecision(2);
    Node* curr = list.head;
    while (curr != nullptr)
    {
        Doctor& d = curr->doctor;
        fout << std::setw(width - 10) << d.code;
        print_text(fout, d.name, width + 10);
        fout << std::setw(width) << d.rate;
        print_text(fout, d.specialty, width);
        fout << std::endl;
        curr = curr->next;
    }
    fout.close();
}

Node* find_node(struct List& list, int code)
{
    Node* curr = list.head;
    while (curr != nullptr)
    {
        if (curr->doctor.code == code) return curr;
        curr = curr->next;
    }
    return nullptr;
}

void read_data_attentions_file(const char* filepath, struct List& list)
{
    std::ifstream fin;
    open_input_file(fin, filepath);
    Date f;
    Time admission_t, discharge_t;
    int doctor_code;
    while (true)
    {
        // 1/04/2023,01:21:00,691-12-9990,03:13:54,4393,
        f = read_date(fin, true);
        if (fin.eof()) break;
        while (true)
        {
            Attention a{};
            admission_t = read_time(fin, true);
            a.patient = read_code(fin, true);
            discharge_t = read_time(fin, true);
            doctor_code = read_int(fin, false);
            a.duration.total_sec = discharge_t.total_sec - admission_t.total_sec;
            if (discharge_t.total_sec < admission_t.total_sec)
                a.duration.total_sec = 24 * 3600 - admission_t.total_sec + discharge_t.total_sec;
            a.date = f;
            Node* curr = find_node(list, doctor_code);
            if (curr != nullptr)
            {
                if (curr->doctor.attentions == nullptr) curr->doctor.attentions = new Attention[MAX_ATTENTIONS];
                curr->doctor.attentions[curr->doctor.attentions_count] = a;
                curr->doctor.attentions_count++;
            }
            else
            {
                std::cout << "Could not found code " << doctor_code << std::endl;
            }
            char delimiter = fin.get();
            if (delimiter == '\n' or fin.eof()) break;
        }
    }
    fin.close();
}

void update_care_revenue(struct List& list)
{
    Node* curr = list.head;
    while (curr != nullptr)
    {
        for (int i = 0; i < curr->doctor.attentions_count; i++)
        {
            curr->doctor.care_revenue += curr->doctor.rate * curr->doctor.attentions[i].duration.total_sec / 3600.0;
        }
        curr = curr->next;
    }
}

void print_attentions(std::ofstream& fout, Node* curr)
{
    int width = LINE_WIDTH / COLUMNS;
    Doctor& d = curr->doctor;
    for (int i = 0; i < d.attentions_count; i++)
    {
        Attention& a = d.attentions[i];
        fout << i + 1 << ") ";
        print_date(fout, a.date, width - 3);
        print_code(fout, a.patient, width - 2);
        print_time(fout, a.duration, width + 2);
        fout << d.rate * a.duration.total_sec / 3600.0;
        fout << std::endl;
    }
}

void print_statistics(std::ofstream& fout, struct Node* curr)
{
    print_line(fout, LINE_WIDTH, '=');
    fout << "TOTAL ATTENTIONS: " << curr->doctor.attentions_count << std::endl;
    fout << "TOTAL CARE REVENUE: " << curr->doctor.care_revenue << std::endl;
    print_line(fout, LINE_WIDTH, '=');
}

void print_header(std::ofstream& fout, Node* n, int i)
{
    Doctor& d = n->doctor;
    fout << i + 1 << ")  DOCTOR: " << std::endl;
    fout << "CODE: " << d.code << std::endl;
    fout << "NAME: " << d.name << std::endl;
    fout << "RATE: " << d.rate << std::endl;
    fout << "SPECIALTY: " << d.specialty << std::endl;
    print_line(fout, LINE_WIDTH, '=');
    fout << "ATTENTIONS: " << std::endl;
    int width = LINE_WIDTH / COLUMNS;
    print_text(fout, "No. DATE", width);
    print_text(fout, "PATIENT CODE", width);
    print_text(fout, "DURATION", width);
    print_text(fout, "CARE REVENUE", width);
    fout << std::endl;
}

void print_report(const char* filepath, struct List& list)
{
    std::ofstream fout;
    open_output_file(fout, filepath);
    Node* curr = list.head;
    fout << std::fixed << std::setprecision(2);
    int i = 0;
    while (curr != nullptr)
    {
        print_header(fout, curr, i);
        print_attentions(fout, curr);
        print_statistics(fout, curr);
        i++;
        curr = curr->next;
    }
    fout.close();
}
