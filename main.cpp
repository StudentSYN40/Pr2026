#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <algorithm>

using namespace std;

// Класс WORKER
class WORKER {
private:
    string fullName;      // Фамилия и инициалы
    string position;      // Должность
    string department;    // Факультет/Отдел
    double salary;        // Зарплата
    int hireYear;         // Год поступления на работу
    string degree;        // Ученая степень (дополнительно)
    
public:
    // Конструкторы
    WORKER() : fullName("Не указано"), position("Не указана"), 
               department("Не указан"), salary(0.0), hireYear(2000), degree("Нет") {}
    
    WORKER(string name, string pos, string dept, double sal, int year, string deg = "Нет")
        : fullName(name), position(pos), department(dept), 
          salary(sal), hireYear(year), degree(deg) {
        if (salary < 0) salary = 0;
        if (hireYear < 1900 || hireYear > 2024) hireYear = 2000;
    }
    
    // Деструктор
    ~WORKER() {
        // При необходимости можно добавить логирование
    }
    
    // Методы изменения полей (сеттеры)
    void setFullName(const string& name) {
        if (!name.empty()) fullName = name;
    }
    
    void setPosition(const string& pos) {
        if (!pos.empty()) position = pos;
    }
    
    void setDepartment(const string& dept) {
        if (!dept.empty()) department = dept;
    }
    
    void setSalary(double sal) {
        if (sal >= 0) salary = sal;
        else cout << "Ошибка: зарплата не может быть отрицательной!" << endl;
    }
    
    void setHireYear(int year) {
        if (year >= 1900 && year <= 2024) hireYear = year;
        else cout << "Ошибка: некорректный год приема!" << endl;
    }
    
    void setDegree(const string& deg) {
        degree = deg;
    }
    
    // Методы получения значений (геттеры)
    string getFullName() const { return fullName; }
    string getPosition() const { return position; }
    string getDepartment() const { return department; }
    double getSalary() const { return salary; }
    int getHireYear() const { return hireYear; }
    string getDegree() const { return degree; }
    
    // Расчет стажа работы
    int calculateExperience(int currentYear = 2024) const {
        return (hireYear > 0) ? (currentYear - hireYear) : 0;
    }
    
    // Проверка стажа
    bool hasExperienceMoreThan(int years, int currentYear = 2024) const {
        return calculateExperience(currentYear) > years;
    }
    
    // Отображение полной информации
    void display() const {
        cout << "\n" << string(40, '=') << endl;
        cout << "ФИО: " << fullName << endl;
        cout << "Должность: " << position << endl;
        cout << "Факультет/Отдел: " << department << endl;
        cout << "Ученая степень: " << degree << endl;
        cout << "Зарплата: " << fixed << setprecision(2) << salary << " руб." << endl;
        cout << "Год приема: " << hireYear << endl;
        cout << "Стаж работы: " << calculateExperience() << " лет" << endl;
        cout << string(40, '=') << endl;
    }
    
    // Краткое отображение (для вывода по стажу)
    void displayBrief() const {
        cout << fullName << " - " << position << " (" << department 
             << "), стаж: " << calculateExperience() << " лет" << endl;
    }
};

// Функция для создания демонстрационной базы
vector<WORKER> createDemoDatabase() {
    vector<WORKER> workers;
    
    cout << "\nСоздание демонстрационной базы сотрудников Университета 'Синергия'..." << endl;
    
    workers.push_back(WORKER("Иванов А.Н.", "Декан", "Факультет экономики", 
                             150000.0, 2010, "Доктор экономических наук"));
    workers.push_back(WORKER("Петрова С.М.", "Доцент", "Факультет информационных технологий", 
                             120000.0, 2015, "Кандидат технических наук"));
    workers.push_back(WORKER("Сидоров В.К.", "Старший преподаватель", "Факультет лингвистики", 
                             95000.0, 2020, "Нет"));
    workers.push_back(WORKER("Фонарова Е.П.", "Профессор", "Юридический факультет", 
                             180000.0, 2005, "Доктор юридических наук"));
    workers.push_back(WORKER("Морозов Д.С.", "Ассистент", "Факультет дизайна", 
                             70000.0, 2022, "Нет"));
    
    cout << "Создано " << workers.size() << " тестовых записей." << endl;
    return workers;
}

// Функция ввода нового сотрудника
WORKER inputNewWorker() {
    string name, position, department, degree;
    double salary;
    int year;
    
    cout << "\n--- Ввод данных нового сотрудника ---" << endl;
    
    cout << "Фамилия и инициалы: ";
    getline(cin >> ws, name);
    
    cout << "Должность: ";
    getline(cin >> ws, position);
    
    cout << "Факультет/Отдел: ";
    getline(cin >> ws, department);
    
    cout << "Ученая степень (если нет - нажмите Enter): ";
    getline(cin >> ws, degree);
    if (degree.empty()) degree = "Нет";
    
    // Ввод зарплаты с проверкой
    while (true) {
        cout << "Зарплата (руб.): ";
        if (cin >> salary && salary >= 0) {
            break;
        }
        cout << "Ошибка! Введите неотрицательное число." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    // Ввод года приема с проверкой
    while (true) {
        cout << "Год приема на работу (1900-2024): ";
        if (cin >> year && year >= 1900 && year <= 2024) {
            break;
        }
        cout << "Ошибка! Введите год от 1900 до 2024." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    return WORKER(name, position, department, salary, year, degree);
}

// Основная функция программы
int main() {
    setlocale(LC_ALL, "en_US.UTF-8");
    
    vector<WORKER> workers = createDemoDatabase();
    int choice;
    
    do {
        cout << "\n=== СИСТЕМА УЧЕТА ПЕРСОНАЛА УНИВЕРСИТЕТА 'СИНЕРГИЯ' ===" << endl;
        cout << "1. Добавить нового сотрудника" << endl;
        cout << "2. Показать всех сотрудников" << endl;
        cout << "3. Найти сотрудников по стажу работы" << endl;
        cout << "4. Статистика по зарплатам" << endl;
        cout << "0. Выход из программы" << endl;
        cout << "Выберите действие: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода! Попробуйте снова." << endl;
            continue;
        }
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                // Добавление нового сотрудника
                WORKER newWorker = inputNewWorker();
                workers.push_back(newWorker);
                cout << "\nСотрудник успешно добавлен!" << endl;
                break;
            }
            
            case 2: {
                // Показать всех сотрудников
                if (workers.empty()) {
                    cout << "\nБаза сотрудников пуста." << endl;
                    break;
                }
                
                cout << "\n=== ВСЕ СОТРУДНИКИ (" << workers.size() << " чел.) ===" << endl;
                for (size_t i = 0; i < workers.size(); i++) {
                    cout << "\nСотрудник №" << (i + 1) << ":";
                    workers[i].display();
                }
                break;
            }
            
            case 3: {
                // Поиск сотрудников по стажу
                if (workers.empty()) {
                    cout << "\nБаза сотрудников пуста." << endl;
                    break;
                }
                
                int minExperience;
                cout << "\n=== ПОИСК СОТРУДНИКОВ ПО СТАЖУ ===" << endl;
                cout << "Введите минимальный стаж (лет): ";
                
                if (!(cin >> minExperience) || minExperience < 0) {
                    cout << "Ошибка ввода!" << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                
                cout << "\nСотрудники со стажем более " << minExperience << " лет:" << endl;
                cout << string(50, '-') << endl;
                
                bool found = false;
                int currentYear = 2024;
                
                for (const auto& worker : workers) {
                    if (worker.hasExperienceMoreThan(minExperience, currentYear)) {
                        worker.displayBrief();
                        found = true;
                    }
                }
                
                // Если таких работников нет, вывести соответствующее сообщение
                if (!found) {
                    cout << "Сотрудников со стажем более " << minExperience 
                         << " лет не найдено." << endl;
                }
                
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
            
            case 4: {
                // Статистика по зарплатам
                if (workers.empty()) {
                    cout << "\nНет данных для расчета." << endl;
                    break;
                }
                
                double total = 0, maxSalary = workers[0].getSalary(), 
                       minSalary = workers[0].getSalary();
                
                for (const auto& worker : workers) {
                    double salary = worker.getSalary();
                    total += salary;
                    if (salary > maxSalary) maxSalary = salary;
                    if (salary < minSalary) minSalary = salary;
                }
                
                cout << "\n=== СТАТИСТИКА ПО ЗАРПЛАТАМ ===" << endl;
                cout << "Всего сотрудников: " << workers.size() << endl;
                cout << "Средняя зарплата: " << fixed << setprecision(2) 
                     << (total / workers.size()) << " руб." << endl;
                cout << "Максимальная зарплата: " << maxSalary << " руб." << endl;
                cout << "Минимальная зарплата: " << minSalary << " руб." << endl;
                break;
            }
            
            case 0: {
                cout << "\nЗавершение работы программы..." << endl;
                break;
            }
            
            default: {
                cout << "\nНеверный выбор! Попробуйте снова." << endl;
                break;
            }
        }
        
    } while (choice != 0);
    
    cout << "\nПрограмма завершена." << endl;
    return 0;
}