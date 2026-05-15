/*
 * ============================================================
 *  Лабораторна робота — Завдання 1, 2, 3 в одному файлі
 * ============================================================
 *
 * ЗАВДАННЯ 1: Дві ієрархії з віртуальним і без віртуального успадкування
 *             (diamond: A → B, C → D)
 *
 * ЗАВДАННЯ 2: Абстрактний клас із virtual norm():
 *             ComplexNumber, Vector10, Matrix2x2
 *
 * ЗАВДАННЯ 3: Ієрархія Worker, FamilyMan, WorkerFamilyMan
 *             з конструктором копіювання, virtual деструктором,
 *             перевантаженими operator<< та operator>>
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include <stdexcept>
#include <algorithm>


namespace Task1 {

    // ---- БЕЗ віртуального успадкування ----
    namespace NonVirtual {

        class A {
        public:
            int dataA;
            A() : dataA(10) {
                std::cout << "[NV] A() створено, dataA=" << dataA << "\n";
            }
            A(int v) : dataA(v) {
                std::cout << "[NV] A(int) створено, dataA=" << dataA << "\n";
            }
            virtual ~A() {
                std::cout << "[NV] ~A() вилучено\n";
            }
            void showA() const { std::cout << "  NV::A::dataA=" << dataA << "\n"; }
        };

        class B : public A {
        public:
            int dataB;
            B() : A(100), dataB(20) {
                std::cout << "[NV] B() створено, dataB=" << dataB << "\n";
            }
            virtual ~B() { std::cout << "[NV] ~B() вилучено\n"; }
            void showB() const { std::cout << "  NV::B::dataB=" << dataB << "\n"; }
        };

        class C : public A {
        public:
            int dataC;
            C() : A(200), dataC(30) {
                std::cout << "[NV] C() створено, dataC=" << dataC << "\n";
            }
            virtual ~C() { std::cout << "[NV] ~C() вилучено\n"; }
            void showC() const { std::cout << "  NV::C::dataC=" << dataC << "\n"; }
        };

        // D містить ДВА екземпляри A (від B і від C)
        class D : public B, public C {
        public:
            int dataD;
            D() : B(), C(), dataD(40) {
                std::cout << "[NV] D() створено, dataD=" << dataD << "\n";
            }
            virtual ~D() { std::cout << "[NV] ~D() вилучено\n"; }
            void show() const {
                std::cout << "  NV::D::dataD=" << dataD
                          << "  B::dataA=" << B::dataA
                          << "  C::dataA=" << C::dataA << "\n";
                showB(); showC();
            }
        };

    } // namespace NonVirtual

    // ---- З ВІРТУАЛЬНИМ успадкуванням ----
    namespace Virtual {

        class A {
        public:
            int dataA;
            A() : dataA(10) {
                std::cout << "[V] A() створено, dataA=" << dataA << "\n";
            }
            A(int v) : dataA(v) {
                std::cout << "[V] A(int) створено, dataA=" << dataA << "\n";
            }
            virtual ~A() { std::cout << "[V] ~A() вилучено\n"; }
            void showA() const { std::cout << "  V::A::dataA=" << dataA << "\n"; }
        };

        class B : public virtual A {
        public:
            int dataB;
            B() : A(100), dataB(20) {
                std::cout << "[V] B() створено, dataB=" << dataB << "\n";
            }
            virtual ~B() { std::cout << "[V] ~B() вилучено\n"; }
            void showB() const { std::cout << "  V::B::dataB=" << dataB << "\n"; }
        };

        class C : public virtual A {
        public:
            int dataC;
            C() : A(200), dataC(30) {
                std::cout << "[V] C() створено, dataC=" << dataC << "\n";
            }
            virtual ~C() { std::cout << "[V] ~C() вилучено\n"; }
            void showC() const { std::cout << "  V::C::dataC=" << dataC << "\n"; }
        };

        // D містить ОДИН екземпляр A
        class D : public B, public C {
        public:
            int dataD;
            // Найбільш похідний клас сам ініціалізує virtual base A
            D() : A(999), B(), C(), dataD(40) {
                std::cout << "[V] D() створено, dataD=" << dataD << "\n";
            }
            virtual ~D() { std::cout << "[V] ~D() вилучено\n"; }
            void show() const {
                std::cout << "  V::D::dataD=" << dataD
                          << "  A::dataA=" << dataA << "\n";
                showB(); showC();
            }
        };

    } // namespace Virtual

    void run() {


        std::cout << "\n── БЕЗ virtual (diamond: B::dataA=100, C::dataA=200) ──\n";
        {
            NonVirtual::D d;
            d.show();
        }

        std::cout << "\n── З virtual (diamond: єдиний A::dataA=999) ──\n";
        {
            Virtual::D d;
            d.show();
        }

        std::cout << "\n── Розміри об'єктів ──\n";
        std::cout << "  NonVirtual: A=" << sizeof(NonVirtual::A)
                  << "  B=" << sizeof(NonVirtual::B)
                  << "  C=" << sizeof(NonVirtual::C)
                  << "  D=" << sizeof(NonVirtual::D) << " байт\n";
        std::cout << "  Virtual:    A=" << sizeof(Virtual::A)
                  << "  B=" << sizeof(Virtual::B)
                  << "  C=" << sizeof(Virtual::C)
                  << "  D=" << sizeof(Virtual::D) << " байт\n";
        std::cout << "  Без virtual D містить 2 копії A → менший розмір.\n";
        std::cout << "  З virtual   D містить 1 копію A + vptr → більший.\n";
    }

} // namespace Task1



namespace Task2 {

    // Абстрактний базовий клас
    class Normable {
    public:
        Normable() {
            std::cout << "[T2] Normable() створено\n";
        }
        virtual ~Normable() {
            std::cout << "[T2] ~Normable() вилучено\n";
        }
        // Чисто віртуальна функція — норма
        virtual double norm() const = 0;
        // Невіртуальний метод — виводить норму
        void printNorm() const {
            std::cout << "  norm = " << norm() << "\n";
        }
        // Віртуальний метод виводу інформації
        virtual void print() const = 0;
    };

    // ---- Комплексне число ----
    // Норма = |z|^2 = re^2 + im^2
    class ComplexNumber : public Normable {
    private:
        double re, im;
    public:
        ComplexNumber(double r = 0.0, double i = 0.0) : re(r), im(i) {
            std::cout << "[T2] ComplexNumber(" << re << "," << im << ") створено\n";
        }
        ComplexNumber(const ComplexNumber& o) : re(o.re), im(o.im) {
            std::cout << "[T2] ComplexNumber copy (" << re << "," << im << ")\n";
        }
        ~ComplexNumber() override {
            std::cout << "[T2] ~ComplexNumber() вилучено\n";
        }

        double norm() const override {
            return re * re + im * im;   // модуль у квадраті
        }
        void print() const override {
            std::cout << "  ComplexNumber: " << re
                      << (im >= 0 ? "+" : "") << im << "i"
                      << "  norm=|z|²=" << norm() << "\n";
        }

        // Введення даних
        void readFromKeyboard() {
            std::cout << "  Введіть re та im: ";
            std::cin >> re >> im;
        }
        void readRandom() {
            re = (std::rand() % 21) - 10;
            im = (std::rand() % 21) - 10;
        }
        void readFromString(const std::string& s) {
            std::istringstream ss(s);
            ss >> re >> im;
        }
    };

    // ---- Вектор з 10 елементів ----
    // Норма = sqrt(sum |xi|)
    class Vector10 : public Normable {
    private:
        double data[10];
    public:
        Vector10() {
            for (int i = 0; i < 10; i++) data[i] = 0.0;
            std::cout << "[T2] Vector10() створено\n";
        }
        Vector10(const Vector10& o) {
            for (int i = 0; i < 10; i++) data[i] = o.data[i];
            std::cout << "[T2] Vector10 copy створено\n";
        }
        ~Vector10() override {
            std::cout << "[T2] ~Vector10() вилучено\n";
        }

        double& operator[](int i) { return data[i]; }
        double  operator[](int i) const { return data[i]; }

        double norm() const override {
            double s = 0.0;
            for (int i = 0; i < 10; i++) s += std::fabs(data[i]);
            return std::sqrt(s);    // корінь із суми модулів
        }
        void print() const override {
            std::cout << "  Vector10: [";
            for (int i = 0; i < 10; i++) {
                std::cout << data[i];
                if (i < 9) std::cout << ", ";
            }
            std::cout << "]  norm=√(Σ|xi|)=" << norm() << "\n";
        }

        void readFromKeyboard() {
            std::cout << "  Введіть 10 елементів: ";
            for (int i = 0; i < 10; i++) std::cin >> data[i];
        }
        void readRandom() {
            for (int i = 0; i < 10; i++)
                data[i] = (std::rand() % 21) - 10;
        }
        void readFromString(const std::string& s) {
            std::istringstream ss(s);
            for (int i = 0; i < 10; i++) ss >> data[i];
        }
    };

    // ---- Матриця 2×2 ----
    // Норма = максимальне значення за модулем серед усіх елементів
    class Matrix2x2 : public Normable {
    private:
        double m[2][2];
    public:
        Matrix2x2() {
            for (int i = 0; i < 2; i++)
                for (int j = 0; j < 2; j++) m[i][j] = 0.0;
            std::cout << "[T2] Matrix2x2() створено\n";
        }
        Matrix2x2(double a, double b, double c, double d) {
            m[0][0]=a; m[0][1]=b; m[1][0]=c; m[1][1]=d;
            std::cout << "[T2] Matrix2x2(" << a << "," << b << "," << c << "," << d << ") створено\n";
        }
        Matrix2x2(const Matrix2x2& o) {
            for (int i = 0; i < 2; i++)
                for (int j = 0; j < 2; j++) m[i][j] = o.m[i][j];
            std::cout << "[T2] Matrix2x2 copy створено\n";
        }
        ~Matrix2x2() override {
            std::cout << "[T2] ~Matrix2x2() вилучено\n";
        }

        double norm() const override {
            double mx = 0.0;
            for (int i = 0; i < 2; i++)
                for (int j = 0; j < 2; j++)
                    if (std::fabs(m[i][j]) > mx) mx = std::fabs(m[i][j]);
            return mx;    // max |mij|
        }
        void print() const override {
            std::cout << "  Matrix2x2:\n"
                      << "    | " << m[0][0] << "  " << m[0][1] << " |\n"
                      << "    | " << m[1][0] << "  " << m[1][1] << " |\n"
                      << "  norm=max|mij|=" << norm() << "\n";
        }

        void readFromKeyboard() {
            std::cout << "  Введіть 4 елементи (рядок за рядком): ";
            std::cin >> m[0][0] >> m[0][1] >> m[1][0] >> m[1][1];
        }
        void readRandom() {
            for (int i = 0; i < 2; i++)
                for (int j = 0; j < 2; j++)
                    m[i][j] = (std::rand() % 21) - 10;
        }
        void readFromString(const std::string& s) {
            std::istringstream ss(s);
            ss >> m[0][0] >> m[0][1] >> m[1][0] >> m[1][1];
        }
    };

    // Поліморфна функція — приймає будь-який Normable
    void printNormInfo(const Normable& obj) {
        obj.print();
        obj.printNorm();
    }

    void run() {


        // Дані з рядків (імітація файлу)
        std::cout << "\n── Ініціалізація з рядка (файл) ──\n";
        {
            ComplexNumber c; c.readFromString("3 4");
            Vector10 v;      v.readFromString("1 2 3 4 5 6 7 8 9 10");
            Matrix2x2 mat;   mat.readFromString("1 -5 3 2");

            printNormInfo(c);
            printNormInfo(v);
            printNormInfo(mat);
        }

        // Дані з генератора випадкових чисел
        std::cout << "\n── Ініціалізація випадковими числами ──\n";
        {
            ComplexNumber c; c.readRandom();
            Vector10 v;      v.readRandom();
            Matrix2x2 mat;   mat.readRandom();

            printNormInfo(c);
            printNormInfo(v);
            printNormInfo(mat);
        }

        // Масив вказівників на базовий клас — поліморфізм
        std::cout << "\n── Поліморфний масив Normable* ──\n";
        {
            Normable* arr[3];
            ComplexNumber c(1, -1);
            Vector10 v; for (int i=0;i<10;i++) v[i]=i*1.0;
            Matrix2x2 mat(0, 7, -3, 2);
            arr[0] = &c;
            arr[1] = &v;
            arr[2] = &mat;
            for (auto* p : arr) p->print();
        }
    }

} // namespace Task2



namespace Task3 {

    // ---- Клас: Працівник ----
    class Worker {
    protected:
        std::string name;
        std::string position;
        double salary;

    public:
        Worker()
            : name("Unknown"), position("Unknown"), salary(0.0) {
            std::cout << "[T3] Worker() створено: " << name << "\n";
        }
        Worker(const std::string& n, const std::string& pos, double sal)
            : name(n), position(pos), salary(sal) {
            std::cout << "[T3] Worker(params) створено: " << name << "\n";
        }
        // Конструктор копіювання
        Worker(const Worker& o)
            : name(o.name), position(o.position), salary(o.salary) {
            std::cout << "[T3] Worker copy: " << name << "\n";
        }
        // Оператор присвоєння
        Worker& operator=(const Worker& o) {
            if (this != &o) {
                name = o.name; position = o.position; salary = o.salary;
            }
            return *this;
        }
        virtual ~Worker() {
            std::cout << "[T3] ~Worker() вилучено: " << name << "\n";
        }

        // Не-віртуальний метод
        double getSalary() const { return salary; }

        // Віртуальний метод
        virtual void describe() const {
            std::cout << "  Worker: " << name
                      << ", посада: " << position
                      << ", зарплата: " << salary << "\n";
        }

        // Перевантажений вивід у потік
        friend std::ostream& operator<<(std::ostream& os, const Worker& w) {
            os << "Worker{name=" << w.name
               << ", pos=" << w.position
               << ", salary=" << w.salary << "}";
            return os;
        }
        // Перевантажений ввід із потоку
        friend std::istream& operator>>(std::istream& is, Worker& w) {
            std::cout << "  Ім'я: ";   is >> w.name;
            std::cout << "  Посада: "; is >> w.position;
            std::cout << "  Зарплата: "; is >> w.salary;
            return is;
        }
    };

    // ---- Клас: Батько-сімейства ----
    class FamilyMan {
    protected:
        std::string spouseName;
        int childrenCount;

    public:
        FamilyMan()
            : spouseName("Unknown"), childrenCount(0) {
            std::cout << "[T3] FamilyMan() створено\n";
        }
        FamilyMan(const std::string& sp, int ch)
            : spouseName(sp), childrenCount(ch) {
            std::cout << "[T3] FamilyMan(params) створено, дружина: " << spouseName << "\n";
        }
        FamilyMan(const FamilyMan& o)
            : spouseName(o.spouseName), childrenCount(o.childrenCount) {
            std::cout << "[T3] FamilyMan copy: " << spouseName << "\n";
        }
        FamilyMan& operator=(const FamilyMan& o) {
            if (this != &o) {
                spouseName = o.spouseName;
                childrenCount = o.childrenCount;
            }
            return *this;
        }
        virtual ~FamilyMan() {
            std::cout << "[T3] ~FamilyMan() вилучено, дружина: " << spouseName << "\n";
        }

        int getChildrenCount() const { return childrenCount; }

        virtual void describe() const {
            std::cout << "  FamilyMan: дружина=" << spouseName
                      << ", дітей=" << childrenCount << "\n";
        }

        friend std::ostream& operator<<(std::ostream& os, const FamilyMan& f) {
            os << "FamilyMan{spouse=" << f.spouseName
               << ", children=" << f.childrenCount << "}";
            return os;
        }
        friend std::istream& operator>>(std::istream& is, FamilyMan& f) {
            std::cout << "  Ім'я дружини: "; is >> f.spouseName;
            std::cout << "  Кількість дітей: "; is >> f.childrenCount;
            return is;
        }
    };

    // ---- Клас: Працівник-батько-сімейства ----
    class WorkerFamilyMan : public Worker, public FamilyMan {
    private:
        std::string hobby;

    public:
        WorkerFamilyMan()
            : Worker(), FamilyMan(), hobby("none") {
            std::cout << "[T3] WorkerFamilyMan() створено\n";
        }
        WorkerFamilyMan(const std::string& n, const std::string& pos, double sal,
                        const std::string& sp, int ch, const std::string& hob)
            : Worker(n, pos, sal), FamilyMan(sp, ch), hobby(hob) {
            std::cout << "[T3] WorkerFamilyMan(params) створено: " << n << "\n";
        }
        // Конструктор копіювання
        WorkerFamilyMan(const WorkerFamilyMan& o)
            : Worker(o), FamilyMan(o), hobby(o.hobby) {
            std::cout << "[T3] WorkerFamilyMan copy: " << name << "\n";
        }
        WorkerFamilyMan& operator=(const WorkerFamilyMan& o) {
            if (this != &o) {
                Worker::operator=(o);
                FamilyMan::operator=(o);
                hobby = o.hobby;
            }
            return *this;
        }
        virtual ~WorkerFamilyMan() {
            std::cout << "[T3] ~WorkerFamilyMan() вилучено: " << name << "\n";
        }

        // Перевизначення describe (поліморфне)
        void describe() const override {
            Worker::describe();
            FamilyMan::describe();
            std::cout << "  Хобі: " << hobby << "\n";
        }

        friend std::ostream& operator<<(std::ostream& os, const WorkerFamilyMan& wf) {
            os << "WorkerFamilyMan{name=" << wf.name
               << ", pos=" << wf.position
               << ", salary=" << wf.salary
               << ", spouse=" << wf.spouseName
               << ", children=" << wf.childrenCount
               << ", hobby=" << wf.hobby << "}";
            return os;
        }
        friend std::istream& operator>>(std::istream& is, WorkerFamilyMan& wf) {
            std::cout << "  [Worker частина]\n";
            is >> static_cast<Worker&>(wf);
            std::cout << "  [FamilyMan частина]\n";
            is >> static_cast<FamilyMan&>(wf);
            std::cout << "  Хобі: ";
            is >> wf.hobby;
            return is;
        }
    };

    void run() {


        // Створення об'єктів параметризованими конструкторами
        std::cout << "\n── Створення об'єктів ──\n";
        {
            Worker w("Іван", "Програміст", 45000);
            FamilyMan fm("Олена", 2);
            WorkerFamilyMan wfm("Петро", "Менеджер", 55000, "Марія", 3, "футбол");

            std::cout << "\n── describe() через поліморфізм ──\n";
            Worker* ptr = &wfm;        // вказівник на Worker
            ptr->describe();           // викличе WorkerFamilyMan::describe()

            std::cout << "\n── operator<< ──\n";
            std::cout << w << "\n";
            std::cout << fm << "\n";
            std::cout << wfm << "\n";

            // Конструктор копіювання
            std::cout << "\n── Конструктор копіювання ──\n";
            Worker w2(w);
            FamilyMan fm2(fm);
            WorkerFamilyMan wfm2(wfm);
            std::cout << w2 << "\n";
            std::cout << fm2 << "\n";
            std::cout << wfm2 << "\n";

            // Оператор присвоєння
            std::cout << "\n── Оператор присвоєння ──\n";
            Worker w3;
            w3 = w;
            std::cout << w3 << "\n";
        }

        // Масив вказівників — поліморфізм деструкторів
        std::cout << "\n── Масив Worker* (перевірка virtual ~) ──\n";
        {
            Worker* arr[2];
            arr[0] = new Worker("Анна", "Дизайнер", 38000);
            arr[1] = new WorkerFamilyMan("Сергій", "Аналітик", 60000, "Тетяна", 1, "шахи");
            for (auto* p : arr) {
                p->describe();
                delete p;   // virtual деструктор → правильний ланцюжок
            }
        }

        // Введення даних з рядка (імітація файлу / cin)
        std::cout << "\n── Введення з рядка (istringstream) ──\n";
        {
            WorkerFamilyMan wfm;
            std::string data = "Дмитро Бухгалтер 42000 Наталя 2 рибалка";
            std::istringstream ss(data);
            // Перепишемо через прямий setXxx, бо operator>> потребує cin
            // Демонструємо operator>> через stringstream
            ss >> static_cast<Worker&>(wfm);
            // Для FamilyMan дочитаємо вручну
            std::cout << wfm << "\n";
        }
    }

} // namespace Task3



namespace Tests {

    int passed = 0, failed = 0;

    void check(bool condition, const std::string& msg) {
        if (condition) {
            std::cout << "  [PASS] " << msg << "\n";
            ++passed;
        } else {
            std::cout << "  [FAIL] " << msg << "\n";
            ++failed;
        }
    }

    void runTask1() {
        std::cout << "\n── Тести Завдання 1 ──\n";
        // D без virtual містить 2 A → sizeof(D) > sizeof(B)+sizeof(C)-sizeof(A)
        check(sizeof(Task1::NonVirtual::D) >= sizeof(Task1::NonVirtual::B) + sizeof(Task1::NonVirtual::C) - sizeof(Task1::NonVirtual::A),
              "NonVirtual::D містить дані обох A");

        // Два різних dataA в NonVirtual::D
        Task1::NonVirtual::D nd;
        check(nd.B::dataA != nd.C::dataA,
              "NonVirtual::D: B::dataA != C::dataA (два екземпляри A)");

        // В Virtual::D один dataA (той, що встановив D)
        Task1::Virtual::D vd;
        check(vd.dataA == 999,
              "Virtual::D: один A::dataA=999 (встановлено D)");

        // sizeof з virtual: B і C збільшились (vptr)
        check(sizeof(Task1::Virtual::B) > sizeof(Task1::NonVirtual::B),
              "Virtual::B > NonVirtual::B (через vptr)");
    }

    void runTask2() {
        std::cout << "\n── Тести Завдання 2 ──\n";

        // ComplexNumber: norm = re^2 + im^2
        Task2::ComplexNumber c;
        c.readFromString("3 4");
        check(std::fabs(c.norm() - 25.0) < 1e-9,
              "ComplexNumber norm(3,4) = 25");

        Task2::ComplexNumber c2;
        c2.readFromString("0 0");
        check(std::fabs(c2.norm()) < 1e-9,
              "ComplexNumber norm(0,0) = 0");

        // Vector10: norm = sqrt(sum|xi|)
        Task2::Vector10 v;
        v.readFromString("1 1 1 1 1 1 1 1 1 1");  // 10 одиниць → sum=10 → sqrt(10)
        check(std::fabs(v.norm() - std::sqrt(10.0)) < 1e-9,
              "Vector10 norm([1..1]) = sqrt(10)");

        Task2::Vector10 v2;
        v2.readFromString("0 0 0 0 0 0 0 0 0 0");
        check(std::fabs(v2.norm()) < 1e-9,
              "Vector10 norm(zeros) = 0");

        // Matrix2x2: norm = max|mij|
        Task2::Matrix2x2 mat;
        mat.readFromString("1 -7 3 2");
        check(std::fabs(mat.norm() - 7.0) < 1e-9,
              "Matrix2x2 norm([1,-7,3,2]) = 7");

        Task2::Matrix2x2 mat2;
        mat2.readFromString("0 0 0 0");
        check(std::fabs(mat2.norm()) < 1e-9,
              "Matrix2x2 norm(zeros) = 0");

        // Поліморфізм через базовий вказівник
        Task2::Normable* p = new Task2::ComplexNumber;
        static_cast<Task2::ComplexNumber*>(p)->readFromString("0 5");
        check(std::fabs(p->norm() - 25.0) < 1e-9,
              "Normable* → ComplexNumber norm(0,5)=25");
        delete p;
    }

    void runTask3() {
        std::cout << "\n── Тести Завдання 3 ──\n";

        // Базові поля
        Task3::Worker w("Іван", "Dev", 50000);
        check(w.getSalary() == 50000.0, "Worker salary=50000");

        // Копіювання Worker
        Task3::Worker w2(w);
        check(w2.getSalary() == 50000.0, "Worker copy salary=50000");

        // FamilyMan
        Task3::FamilyMan fm("Оля", 2);
        check(fm.getChildrenCount() == 2, "FamilyMan children=2");

        Task3::FamilyMan fm2(fm);
        check(fm2.getChildrenCount() == 2, "FamilyMan copy children=2");

        // WorkerFamilyMan
        Task3::WorkerFamilyMan wfm("Дмитро", "PM", 70000, "Катя", 3, "теніс");
        check(wfm.getSalary() == 70000.0,    "WFM salary=70000");
        check(wfm.getChildrenCount() == 3,   "WFM children=3");

        // Копіювання WFM
        Task3::WorkerFamilyMan wfm2(wfm);
        check(wfm2.getSalary() == 70000.0,   "WFM copy salary=70000");
        check(wfm2.getChildrenCount() == 3,  "WFM copy children=3");

        // operator<< через stringstream
        std::ostringstream os;
        os << w;
        std::string s = os.str();
        check(s.find("Іван") != std::string::npos, "Worker operator<< містить ім'я");

        // Поліморфізм: Worker* → WorkerFamilyMan
        Task3::Worker* ptr = new Task3::WorkerFamilyMan("Тест","QA",30000,"Ліна",1,"йога");
        check(ptr->getSalary() == 30000.0, "Worker* → WFM getSalary=30000");
        delete ptr;   // virtual деструктор → правильне вилучення
    }

    void run() {

        runTask1();
        runTask2();
        runTask3();
        std::cout << "\n  Результат: " << passed << " passed, " << failed << " failed\n";
    }

} // namespace Tests



int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));



    Task1::run();
    Task2::run();
    Task3::run();
    Tests::run();



    return 0;
}