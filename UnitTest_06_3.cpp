// UnitTest_06_3.cpp
// Юніт-тести до лабораторної роботи № 6.3 (рекурсивний спосіб), варіант 8.
// Кучер Софія
// Запуск: відкрити цей файл у VS Code і натиснути F5 (або Ctrl+F5).

#define main lab_main          // беремо функції з лаби, але без її main()
#include "Lab_06_3.cpp"
#undef main

#include <sstream>
#include <string>
#include <cmath>

static int passed = 0, failed = 0;

#define CHECK_EQ(expected, actual)                                          \
    do {                                                                    \
        auto e_ = (expected);                                               \
        auto a_ = (actual);                                                 \
        if (e_ == a_) {                                                     \
            ++passed;                                                       \
        } else {                                                            \
            ++failed;                                                       \
            cout << "  FAIL line " << __LINE__ << ": " #actual              \
                 << " = " << a_ << ", expected " << e_ << endl;             \
        }                                                                   \
    } while (0)

#define CHECK_NEAR(expected, actual)                                        \
    do {                                                                    \
        double e_ = (expected), a_ = (actual);                              \
        if (fabs(e_ - a_) < 1e-9) {                                         \
            ++passed;                                                       \
        } else {                                                            \
            ++failed;                                                       \
            cout << "  FAIL line " << __LINE__ << ": " #actual              \
                 << " = " << a_ << ", expected " << e_ << endl;             \
        }                                                                   \
    } while (0)

#define CHECK(cond) CHECK_EQ(true, (bool)(cond))

static void RunTest(const char* name, void (*test)()) {
    int failedBefore = failed;
    test();
    cout << (failed == failedBefore ? "[ OK ] " : "[FAIL] ") << name << endl;
}

static void Summary() {
    cout << endl << "Checks passed: " << passed << ", failed: " << failed << endl;
    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
}

// ---------- SumPositive (звичайна функція) ----------

void TestSumPositive_Mixed() {
    int b[] = {3, -5, 0, 7, -1, 10};
    CHECK_EQ(20, SumPositive(b, 6, 0));
}

void TestSumPositive_NoPositive() {
    int b[] = {-3, -5, 0, -7};
    CHECK_EQ(0, SumPositive(b, 4, 0));
}

void TestSumPositive_AllPositive() {
    int b[] = {1, 2, 3, 4, 5};
    CHECK_EQ(15, SumPositive(b, 5, 0));
}

// ---------- SumPositive (шаблон) ----------

void TestTemplate_Int() {
    int b[] = {3, -5, 0, 7, -1, 10};
    CHECK_EQ(20, SumPositive<int>(b, 6, 0));
}

void TestTemplate_Double() {
    double b[] = {1.5, -2.25, 3.0, -4.5, 5.75, 0.0};
    CHECK_NEAR(10.25, SumPositive<double>(b, 6, 0));
}

void TestTemplate_SameAsOrdinary() {
    int b[20];
    Create(b, 20, -20, 20, 0);
    CHECK_EQ(SumPositive(b, 20, 0), SumPositive<int>(b, 20, 0));
}

int main() {
    srand(1);
    RunTest("SumPositive: mixed elements", TestSumPositive_Mixed);
    RunTest("SumPositive: no positive elements", TestSumPositive_NoPositive);
    RunTest("SumPositive: all elements positive", TestSumPositive_AllPositive);
    RunTest("SumPositive<int>: mixed elements", TestTemplate_Int);
    RunTest("SumPositive<double>: mixed elements", TestTemplate_Double);
    RunTest("template = ordinary function on random array", TestTemplate_SameAsOrdinary);
    Summary();
    system("pause");
    return failed == 0 ? 0 : 1;
}
