// ============================================================================
//  Лабораторная работа № 5. «Жизненный цикл объектов C++ и Виртуальность»
//  Программа 2 из 5 (файл task2.cpp)
//  Тема: проверка принадлежности классу и приведение типов.
// ----------------------------------------------------------------------------
//  Содержание программы:
//   [2.1] виртуальный метод std::string classname(): проблемы проверки типа
//         только по имени класса (иерархия Base -> Desc -> SubDesc, 3 уровня).
//   [2.2] виртуальный метод bool isA(const std::string& classname): отличие
//         от classname() — потомок распознаётся и как предок.
//   [2.3] ОПАСНОЕ приведение типов (C-style cast и static_cast) без проверки —
//         демонстрация того, к чему оно приводит (помечено как ОШИБКА/UB).
//   [2.4] предварительная ручная проверка типа через isA(...) и приведение.
//   [2.5] безопасное приведение dynamic_cast: nullptr для указателя,
//         исключение std::bad_cast для ссылки.
//
//  Единые соглашения по стилю — см. task1.cpp (отступы 4 пробела, классы —
//  PascalCase, методы/переменные — camelCase, члены — m_, везде отладочный
//  вывод std::cout).
//
//  Сборка и запуск:
//     g++ -std=c++17 task2.cpp -o task2 && ./task2
//     Visual Studio: «Файл → Открыть → Папку» (папка lab5), цель task2, Ctrl+F5.
// ============================================================================

#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

// Настройка консоли Windows: корректный вывод кириллицы в кодировке UTF-8.
void setupConsole() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
}

// Печать заголовка раздела программы.
void printSection(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

// ----------------------------------------------------------------------------
// Иерархия из трёх уровней: Base -> Desc -> SubDesc.
// Все классы полиморфные (есть виртуальные методы) — это нужно и для
// classname()/isA(), и для dynamic_cast (RTTI работает только с полиморфными
// классами).
// ----------------------------------------------------------------------------
class Base {
public:
    Base() {
        std::cout << "    Base(): создан объект Base, this=" << this << "\n";
    }

    // Виртуальный деструктор: удаление через Base* корректно для всех потомков.
    virtual ~Base() {
        std::cout << "    ~Base(): уничтожен объект Base, this=" << this << "\n";
    }

    // Возвращает имя самого точного класса объекта.
    virtual std::string classname() const {
        std::cout << "    [вызван Base::classname()]\n";
        return "Base";
    }

    // Отвечает на вопрос «является ли объект классом classname ИЛИ его
    // потомком». Базовая реализация знает только про "Base".
    virtual bool isA(const std::string& className) const {
        std::cout << "    [вызван Base::isA(\"" << className << "\")]\n";
        return className == "Base";
    }

    void baseOnly() const {
        std::cout << "    Base::baseOnly(): метод только базового класса\n";
    }
};

class Desc : public Base {
public:
    Desc() : m_extra(42) {
        std::cout << "    Desc(): создан объект Desc, this=" << this
                  << ", m_extra=" << m_extra << "\n";
    }

    ~Desc() override {
        std::cout << "    ~Desc(): уничтожен объект Desc, this=" << this << "\n";
    }

    std::string classname() const override {
        std::cout << "    [вызван Desc::classname()]\n";
        return "Desc";
    }

    // Отличие от classname(): Desc — это и Desc, и Base. Проверка идёт по
    // всей цепочке наследования через вызов isA() предка.
    bool isA(const std::string& className) const override {
        std::cout << "    [вызван Desc::isA(\"" << className << "\")]\n";
        return className == "Desc" || Base::isA(className);
    }

    void descOnly() const {
        std::cout << "    Desc::descOnly(): m_extra = " << m_extra << "\n";
    }

private:
    int m_extra;  // дополнительное поле потомка (для демонстрации [2.3])
};

class SubDesc : public Desc {
public:
    SubDesc() {
        std::cout << "    SubDesc(): создан объект SubDesc, this=" << this << "\n";
    }

    ~SubDesc() override {
        std::cout << "    ~SubDesc(): уничтожен объект SubDesc, this=" << this << "\n";
    }

    std::string classname() const override {
        std::cout << "    [вызван SubDesc::classname()]\n";
        return "SubDesc";
    }

    bool isA(const std::string& className) const override {
        std::cout << "    [вызван SubDesc::isA(\"" << className << "\")]\n";
        return className == "SubDesc" || Desc::isA(className);
    }

    void subDescOnly() const {
        std::cout << "    SubDesc::subDescOnly(): метод самого точного класса\n";
    }
};

// ----------------------------------------------------------------------------
// [2.1] Проверка типа только по classname() и её проблемы.
// ----------------------------------------------------------------------------
void testClassname() {
    printSection("[2.1] Проверка типа по classname() и её проблемы");

    std::cout << "Создаю три объекта и храню их через указатели на Base:\n";
    Base* basePtr = new Base();
    Base* descPtr = new Desc();
    Base* subPtr = new SubDesc();

    std::cout << "\nclassname() каждого объекта:\n";
    std::string baseName = basePtr->classname();
    std::string descName = descPtr->classname();
    std::string subName = subPtr->classname();
    std::cout << "  basePtr->classname() = \"" << baseName << "\"\n";
    std::cout << "  descPtr->classname() = \"" << descName << "\"\n";
    std::cout << "  subPtr->classname()  = \"" << subName << "\"\n";

    std::cout << "\nПРОБЛЕМА 1. Проверка «объект — это Desc?» через classname():\n";
    bool descIsDesc = (descName == "Desc");
    bool subIsDesc = (subName == "Desc");
    std::cout << "  descPtr->classname() == \"Desc\" ? "
              << (descIsDesc ? "true" : "false") << "\n";
    std::cout << "  subPtr->classname()  == \"Desc\" ? "
              << (subIsDesc ? "true" : "false") << "\n";
    std::cout << "  ВЫВОД: SubDesc — это потомок Desc (is-a), но проверка НЕ прошла:\n"
                 "  classname() возвращает только самое точное имя класса.\n"
                 "  Код, проверяющий classname() == \"Desc\", ошибочно отвергает SubDesc!\n";

    std::cout << "\nПРОБЛЕМА 2. Опечатка в строке-имени класса:\n";
    bool typoCheck = (descName == "Dsec");
    std::cout << "  descPtr->classname() == \"Dsec\" ? "
              << (typoCheck ? "true" : "false") << "\n";
    std::cout << "  ВЫВОД: опечатка молча даёт false — компилятор строки не проверяет.\n";

    std::cout << "\nПРОБЛЕМА 3. Для каждого класса иерархии нужны отдельные сравнения\n"
                 "  со строками, при добавлении нового класса все проверки надо\n"
                 "  переписывать вручную.\n";

    delete basePtr;
    delete descPtr;
    delete subPtr;
}

// ----------------------------------------------------------------------------
// [2.2] Проверка типа по isA(...) — отличие от classname().
// ----------------------------------------------------------------------------
void testIsA() {
    printSection("[2.2] Проверка типа по isA(...)");

    std::cout << "Создаю SubDesc и проверяю его принадлежность классам:\n";
    SubDesc* subPtr = new SubDesc();

    bool isSubDesc = subPtr->isA("SubDesc");
    std::cout << "  subPtr->isA(\"SubDesc\") = " << (isSubDesc ? "true" : "false") << "\n";
    bool isDesc = subPtr->isA("Desc");
    std::cout << "  subPtr->isA(\"Desc\")    = " << (isDesc ? "true" : "false") << "\n";
    bool isBase = subPtr->isA("Base");
    std::cout << "  subPtr->isA(\"Base\")    = " << (isBase ? "true" : "false") << "\n";
    bool isTypo = subPtr->isA("Dsec");
    std::cout << "  subPtr->isA(\"Dsec\")    = " << (isTypo ? "true" : "false") << "\n";

    std::cout << "  ВЫВОД: isA() проверяет ВСЮ цепочку наследования (видно по\n"
                 "  череде вызовов SubDesc::isA -> Desc::isA -> Base::isA), поэтому\n"
                 "  SubDesc распознаётся и как SubDesc, и как Desc, и как Base.\n"
                 "  Опечатка (\"Dsec\") даёт false, но иерархия при этом работает\n"
                 "  корректно — в отличие от classname() нужно знать только имена\n"
                 "  предков, а не перечислять всех потомков.\n";

    delete subPtr;
}

// ----------------------------------------------------------------------------
// [2.3] ОПАСНОЕ приведение типов: C-style cast и static_cast без проверки.
//
//  ОШИБКА/UB (неопределённое поведение): приведение Base* к Desc* для объекта,
//  который НЕ является Desc, и вызов метода потомка. В демонстрации ниже
//  вместо значения 42 выводится мусор из памяти за пределами объекта Base.
//  В другом приложении это могло бы быть и падение программы. Так делать
//  НЕЛЬЗЯ — раздел существует только ради наглядной демонстрации опасности.
// ----------------------------------------------------------------------------
void testDangerousCast() {
    printSection("[2.3] ОПАСНОЕ приведение типов без проверки (демонстрация ОШИБКИ)");

    std::cout << "Создаю объект Base и храню его как Base*:\n";
    Base* basePtr = new Base();

    std::cout << "ОШИБКА: привожу Base* к Desc* без всякой проверки.\n"
                 "C-style cast: Desc* descPtr = (Desc*)basePtr;\n";
    Desc* descPtr = (Desc*)basePtr;
    std::cout << "  компилятор молчит: приведение выполнено, descPtr = " << descPtr << "\n";

    std::cout << "ОШИБКА: вызываю метод потомка у объекта, который — просто Base:\n";
    descPtr->descOnly();

    std::cout << "  ВЫВОД: вместо 42 вывелся МУСОР — в объекте Base нет поля m_extra,\n"
                 "  читается память за пределами объекта. Это UB: в другом приложении\n"
                 "  тут мог бы быть мусор, тихая порча данных или падение программы.\n";

    std::cout << "\nstatic_cast работает так же опасно (тоже без проверки времени выполнения):\n";
    Desc* descPtr2 = static_cast<Desc*>(basePtr);
    std::cout << "  static_cast<Desc*>(basePtr) = " << descPtr2
              << " — ошибок нет, но объект на самом деле Base.\n";

    std::cout << "\nА если объект НА САМОМ ДЕЛЕ Desc — то же приведение «работает»:\n";
    Base* realDescPtr = new Desc();
    Desc* okPtr = static_cast<Desc*>(realDescPtr);
    okPtr->descOnly();
    std::cout << "  ВЫВОД: 42 на месте — именно поэтому опасное приведение соблазнительно:\n"
                 "  оно молча работает, пока объекты имеют «правильный» тип.\n";

    delete basePtr;
    delete realDescPtr;
}

// ----------------------------------------------------------------------------
// [2.4] Предварительная ручная проверка типа через isA(...) + приведение.
// ----------------------------------------------------------------------------
void testManualCheckIsA() {
    printSection("[2.4] Ручная проверка через isA(...) перед приведением");

    Base* subPtr = new SubDesc();
    std::cout << "Объект SubDesc хранится как Base*. Хочу вызвать descOnly().\n";

    std::cout << "Проверка subPtr->isA(\"Desc\"):\n";
    if (subPtr->isA("Desc")) {
        Desc* descPtr = static_cast<Desc*>(subPtr);  // безопасно: проверка прошла
        std::cout << "  проверка прошла -> static_cast<Desc*> корректен:\n";
        descPtr->descOnly();
    } else {
        std::cout << "  объект не является Desc, приведение отменено\n";
    }

    std::cout << "\nКонтрольный случай: объект Base тем же способом:\n";
    Base* basePtr = new Base();
    if (basePtr->isA("Desc")) {
        std::cout << "  (не должно выполниться)\n";
    } else {
        std::cout << "  проверка НЕ прошла -> приведение не выполняем, ошибки нет.\n"
                     "  ВЫВОД: ручная проверка isA(...) защищает от опасного приведения,\n"
                     "  но опирается на честность самих методов isA.\n";
    }

    delete subPtr;
    delete basePtr;
}

// ----------------------------------------------------------------------------
// [2.5] Безопасное приведение dynamic_cast (требует полиморфного класса/RTTI).
// ----------------------------------------------------------------------------
void testDynamicCast() {
    printSection("[2.5] Безопасное приведение dynamic_cast");

    // --- Неудачное приведение указателя: nullptr ---
    std::cout << "-- dynamic_cast для указателя --\n";
    Base* basePtr = new Base();
    Desc* descPtr = dynamic_cast<Desc*>(basePtr);
    std::cout << "dynamic_cast<Desc*>(указатель на Base) = ";
    if (descPtr == nullptr) {
        std::cout << "nullptr\n";
        std::cout << "  ВЫВОД: dynamic_cast вернул nullptr — объект не является Desc,\n"
                     "  вызывать методы по этому указателю нельзя, но и ошибки нет.\n";
    }

    // --- Успешное приведение: SubDesc «вниз» до Desc ---
    std::cout << "\n-- dynamic_cast «вниз» по иерархии, когда тип подходит --\n";
    SubDesc* subPtr = new SubDesc();
    Desc* okPtr = dynamic_cast<Desc*>(subPtr);
    std::cout << "dynamic_cast<Desc*>(указатель на SubDesc) = " << okPtr << "\n";
    if (okPtr != nullptr) {
        std::cout << "  приведение успешно (SubDesc — это Desc), вызываю descOnly():\n";
        okPtr->descOnly();
    }

    // --- Приведение через ссылку: исключение std::bad_cast ---
    std::cout << "\n-- dynamic_cast для ссылки (при неудаче — исключение) --\n";
    Base& baseRef = *basePtr;
    try {
        Desc& descRef = dynamic_cast<Desc&>(baseRef);
        std::cout << "  (не должно выполниться)\n";
        descRef.descOnly();
    } catch (const std::bad_cast& e) {
        std::cout << "  Поймано исключение std::bad_cast: " << e.what() << "\n"
                     "  ВЫВОД: ссылку нельзя сделать «нулевой», поэтому неудачное\n"
                     "  приведение ссылки dynamic_cast сообщает об ошибке исключением.\n";
    }

    std::cout << "\n  ИТОГ: dynamic_cast — безопасное приведение «вниз» с проверкой\n"
                 "  реального типа объекта во время выполнения; работает только для\n"
                 "  полиморфных классов (с виртуальными методами) и требует RTTI.\n";

    delete basePtr;
    delete subPtr;
}

int main() {
    setupConsole();
    std::cout << "Лабораторная № 5. Программа 2: проверка принадлежности классу\n"
                 "и приведение типов.\n";

    testClassname();         // [2.1]
    testIsA();               // [2.2]
    testDangerousCast();     // [2.3]
    testManualCheckIsA();    // [2.4]
    testDynamicCast();       // [2.5]

    std::cout << "\nПрограмма 2 завершена.\n";
    return 0;
}
