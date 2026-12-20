// ============================================================================
//  Лабораторная работа № 5. «Жизненный цикл объектов C++ и Виртуальность»
//  Программа 5 из 5 (файл task5.cpp)
//  Тема: умные указатели std::unique_ptr и std::shared_ptr,
//        их влияние на жизненный цикл объектов.
// ----------------------------------------------------------------------------
//  Содержание программы:
//   [5.1] std::unique_ptr: создание через std::make_unique и напрямую через new,
//         перенос владения (std::move), досрочное удаление (reset());
//   [5.2] std::shared_ptr: создание через std::make_shared и напрямую через new,
//         счётчик ссылок use_count(), досрочное удаление (reset());
//   [5.3] передача умных указателей в функции (по значению / по const-ссылке) —
//         как меняется владение и use_count();
//   [5.4] возврат умных указателей из функций;
//   [5.5] чем unique_ptr отличается от простого локального объекта,
//         когда что использовать (сводка).
//
//  Единые соглашения по стилю — см. task1.cpp (отступы 4 пробела, классы —
//  PascalCase, методы/переменные — camelCase, члены — m_, везде отладочный
//  вывод std::cout).
//
//  Сборка и запуск:
//     g++ -std=c++17 task5.cpp -o task5 && ./task5
//     Visual Studio: «Файл → Открыть → Папку» (папка lab5), цель task5, Ctrl+F5.
// ============================================================================

#include <iostream>
#include <memory>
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
// Тестовая иерархия Base -> Desc (с отладочным выводом).
// Виртуальный деструктор обязателен: unique_ptr<Base> может хранить объект
// Desc, и удаление должно вызвать ~Desc() (см. программу task1).
// ----------------------------------------------------------------------------
class Base {
public:
    Base() {
        std::cout << "    Base(): создан объект Base, this=" << this << "\n";
    }

    virtual ~Base() {
        std::cout << "    ~Base(): уничтожен объект Base, this=" << this << "\n";
    }

    virtual std::string classname() const {
        return "Base";
    }

    void show() const {
        std::cout << "    show(): объект " << classname()
                  << ", this=" << this << "\n";
    }
};

class Desc : public Base {
public:
    Desc() {
        std::cout << "    Desc(): создан объект Desc, this=" << this << "\n";
    }

    ~Desc() override {
        std::cout << "    ~Desc(): уничтожен объект Desc, this=" << this << "\n";
    }

    std::string classname() const override {
        return "Desc";
    }
};

// ----------------------------------------------------------------------------
// Функции приёма умных указателей.
// ----------------------------------------------------------------------------

// Приём unique_ptr ПО ЗНАЧЕНИЮ = передача ВЛАДЕНИЯ объектом (move).
void takeUniqueByValue(std::unique_ptr<Base> ptr) {
    std::cout << "    takeUniqueByValue: вошли, ptr "
              << (ptr ? "не null" : "null") << "\n";
    ptr->show();
    std::cout << "    takeUniqueByValue: конец функции — объект удалится ЗДЕСЬ,\n"
                 "      потому что владение перешло этой функции\n";
}

// Приём unique_ptr по const-ССЫЛКЕ = владение НЕ передаётся, объектом
// только пользуются.
void takeUniqueByRef(const std::unique_ptr<Base>& ptr) {
    std::cout << "    takeUniqueByRef: вошли, владение НЕ передано\n";
    ptr->show();
    std::cout << "    takeUniqueByRef: конец функции — объект остался у вызывающего\n";
}

// Приём shared_ptr ПО ЗНАЧЕНИЮ = ещё один совладелец: use_count растёт.
void takeSharedByValue(std::shared_ptr<Base> ptr) {
    std::cout << "    takeSharedByValue: вошли, use_count внутри = "
              << ptr.use_count() << "\n";
    ptr->show();
    std::cout << "    takeSharedByValue: конец функции — «лишний» совладелец исчез,\n"
                 "      use_count снова уменьшится\n";
}

// Приём shared_ptr по const-ССЫЛКЕ = без нового владельца, use_count не меняется.
void takeSharedByRef(const std::shared_ptr<Base>& ptr) {
    std::cout << "    takeSharedByRef: вошли, use_count внутри = "
              << ptr.use_count() << " (без копии — как у вызывающего)\n";
    ptr->show();
}

// ----------------------------------------------------------------------------
// Функции возврата умных указателей.
// ----------------------------------------------------------------------------

// Возврат unique_ptr = передача владения вызывающему (move, копировать нельзя).
std::unique_ptr<Base> makeUniqueBase() {
    std::cout << "    makeUniqueBase: создаю Desc в unique_ptr<Base>...\n";
    std::unique_ptr<Base> ptr = std::make_unique<Desc>();
    std::cout << "    makeUniqueBase: return ptr; — владение уходит вызывающему\n";
    return ptr;
}

// Возврат shared_ptr = у вызывающего становится единственный владелец (use_count = 1).
std::shared_ptr<Base> makeSharedBase() {
    std::cout << "    makeSharedBase: создаю Base в shared_ptr...\n";
    std::shared_ptr<Base> ptr = std::make_shared<Base>();
    std::cout << "    makeSharedBase: use_count внутри = " << ptr.use_count() << "\n";
    return ptr;
}

int main() {
    setupConsole();
    std::cout << "Лабораторная № 5. Программа 5: умные указатели unique_ptr\n"
                 "и shared_ptr.\n";

    // ------------------------------------------------------------------
    printSection("[5.1] std::unique_ptr: создание, перенос владения, reset()");
    {
        std::cout << "-- Создание через std::make_unique (рекомендуемый способ) --\n";
        std::unique_ptr<Base> uniquePtr1 = std::make_unique<Base>();
        uniquePtr1->show();

        std::cout << "-- Создание напрямую через new (работает, но хуже) --\n";
        std::unique_ptr<Base> uniquePtr2(new Base());
        uniquePtr2->show();
        std::cout << "  ПОЧЕМУ хуже: при исключении между new и конструктором\n"
                     "  unique_ptr память могла бы утечь; make_unique безопаснее и короче.\n";

        std::cout << "-- Перенос владения: std::move --\n";
        std::unique_ptr<Base> uniquePtr3 = std::move(uniquePtr1);
        std::cout << "  uniquePtr1 " << (uniquePtr1 ? "не null" : "стал null")
                  << ", uniquePtr3 " << (uniquePtr3 ? "не null" : "null") << "\n";
        std::cout << "  unique_ptr НЕЛЬЗЯ копировать — только переносить (std::move):\n"
                     "  владелец всегда ровно один.\n";

        std::cout << "-- Досрочное удаление: reset() --\n";
        uniquePtr3.reset();
        std::cout << "  объект удалён досрочно, uniquePtr3 "
                  << (uniquePtr3 ? "не null" : "стал null") << "\n";

        std::cout << "-- Конец блока: uniquePtr2 удалится сам, без delete --\n";
    }

    // ------------------------------------------------------------------
    printSection("[5.2] std::shared_ptr: создание и счётчик ссылок use_count()");
    std::shared_ptr<Base> sharedPtr1;
    {
        std::cout << "-- Создание через std::make_shared (рекомендуемый способ) --\n";
        sharedPtr1 = std::make_shared<Base>();
        std::cout << "  use_count = " << sharedPtr1.use_count() << "\n";

        std::cout << "-- Создание напрямую через new --\n";
        std::shared_ptr<Base> sharedPtr2(new Base());
        std::cout << "  use_count второго объекта = " << sharedPtr2.use_count() << "\n";
        std::cout << "  ПОЧЕМУ make_shared лучше: объект и контрольный блок (где живёт\n"
                     "  use_count) выделяются ОДНОЙ операцией new — быстрее и безопаснее.\n";

        std::cout << "-- Копирование shared_ptr увеличивает use_count --\n";
        std::shared_ptr<Base> sharedPtr3 = sharedPtr1;
        std::cout << "  после копии: use_count = " << sharedPtr1.use_count() << "\n";
        {
            std::shared_ptr<Base> sharedPtr4 = sharedPtr1;
            std::cout << "  ещё одна копия во вложенном блоке: use_count = "
                      << sharedPtr1.use_count() << "\n";
            std::cout << "  конец вложенного блока: одна копия умрёт...\n";
        }
        std::cout << "  после вложенного блока: use_count = " << sharedPtr1.use_count() << "\n";

        std::cout << "-- Досрочное удаление одного из совладельцев: reset() --\n";
        sharedPtr3.reset();
        std::cout << "  use_count = " << sharedPtr1.use_count() << "\n";
        std::cout << "-- Конец блока: sharedPtr2 удалится сам (его use_count уже 1) --\n";
    }
    std::cout << "  В main остаётся sharedPtr1: use_count = " << sharedPtr1.use_count() << "\n";

    // ------------------------------------------------------------------
    printSection("[5.3] Передача умных указателей в функции");
    std::cout << "-- unique_ptr по значению: владение переходит функции --\n";
    {
        std::unique_ptr<Base> uniquePtr = std::make_unique<Base>();
        std::cout << "  до вызова: uniquePtr " << (uniquePtr ? "не null" : "null") << "\n";
        takeUniqueByValue(std::move(uniquePtr));
        std::cout << "  после вызова: uniquePtr " << (uniquePtr ? "не null" : "стал null")
                  << " — объект уничтожен внутри функции\n";
    }

    std::cout << "\n-- unique_ptr по const-ссылке: владение остаётся у вызывающего --\n";
    {
        std::unique_ptr<Base> uniquePtr = std::make_unique<Base>();
        takeUniqueByRef(uniquePtr);
        std::cout << "  после вызова: uniquePtr " << (uniquePtr ? "не null" : "null")
                  << " — объект жив, удалится в конце блока\n";
    }

    std::cout << "\n-- shared_ptr по значению: use_count растёт внутри функции --\n";
    {
        std::shared_ptr<Base> sharedPtr = std::make_shared<Base>();
        std::cout << "  до вызова: use_count = " << sharedPtr.use_count() << "\n";
        takeSharedByValue(sharedPtr);
        std::cout << "  после вызова: use_count = " << sharedPtr.use_count() << "\n";
    }

    std::cout << "\n-- shared_ptr по const-ссылке: use_count не меняется --\n";
    {
        std::shared_ptr<Base> sharedPtr = std::make_shared<Base>();
        std::cout << "  до вызова: use_count = " << sharedPtr.use_count() << "\n";
        takeSharedByRef(sharedPtr);
        std::cout << "  после вызова: use_count = " << sharedPtr.use_count() << "\n";
    }

    // ------------------------------------------------------------------
    printSection("[5.4] Возврат умных указателей из функций");
    {
        std::cout << "-- unique_ptr из функции: владение переходит в main --\n";
        std::unique_ptr<Base> uniquePtr = makeUniqueBase();
        std::cout << "  в main: uniquePtr " << (uniquePtr ? "не null" : "null")
                  << ", объект жив:\n";
        uniquePtr->show();
        std::cout << "  конец блока: удалится ~Desc() и ~Base() (виртуальный деструктор!)\n";
    }
    {
        std::cout << "\n-- shared_ptr из функции: в main use_count = 1 --\n";
        std::shared_ptr<Base> sharedPtr = makeSharedBase();
        std::cout << "  в main: use_count = " << sharedPtr.use_count() << "\n";
        std::shared_ptr<Base> copyPtr = sharedPtr;
        std::cout << "  после копии copyPtr: use_count = " << sharedPtr.use_count() << "\n";
        std::cout << "  конец блока: обе копии умрут, use_count дойдёт до 0,\n"
                     "  объект удалится автоматически\n";
    }

    // ------------------------------------------------------------------
    printSection("[5.5] unique_ptr и shared_ptr против простого локального объекта");
    std::cout <<
        "  Простой локальный объект (Base obj;):\n"
        "    + не нужна динамическая память, работа быстрее всего;\n"
        "    + время жизни строго ограничено областью видимости;\n"
        "    - нельзя перенести владение в другую функцию/контейнер,\n"
        "      нельзя вернуть «живой» объект без копирования, нельзя\n"
        "      хранить объекты разных классов в одном массиве без указателей.\n"
        "  std::unique_ptr (один владелец):\n"
        "    + объект в куче удаляется САМ (никаких delete и утечек);\n"
        "    + владение можно перенести (std::move) — в функцию, из функции,\n"
        "      в контейнер; размер как у обычного указателя;\n"
        "    + удобен для полиморфных объектов (unique_ptr<Base> хранит Desc);\n"
        "    - копировать нельзя (это и есть гарантия единственного владельца);\n"
        "    - выделение в куче дороже стека.\n"
        "  std::shared_ptr (несколько совладельцев):\n"
        "    + объект жив, пока есть хотя бы один владелец (use_count);\n"
        "    + удобно, когда время жизни объекта определяется несколькими\n"
        "      пользователями (кэш, подписки, разделяемые ресурсы);\n"
        "    - дороже unique_ptr: контрольный блок + атомарный счётчик;\n"
        "    - циклы shared_ptr приводят к утечкам (нужен weak_ptr).\n"
        "  КОГДА ЧТО ИСПОЛЬЗОВАТЬ:\n"
        "    * если объект не нужен за пределами одной функции — локальный;\n"
        "    * динамический объект с одним владельцем — unique_ptr (почти всегда\n"
        "      вместо голых new/delete);\n"
        "    * действительно разделяемое владение — shared_ptr;\n"
        "    * голый указатель (Base*) — только как «невладеющая ссылка» на объект,\n"
        "      чей жизненный цикл кто-то другой держит под контролем.\n";

    std::cout << "\n-- Конец main: sharedPtr1 удалится при выходе из main,\n"
                 "   use_count = " << sharedPtr1.use_count() << " -> 0 --\n";
    std::cout << "\nПрограмма 5 завершена.\n";
    return 0;
}
