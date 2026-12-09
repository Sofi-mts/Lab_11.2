// Юніт-тест до лабораторної роботи № 11.2, варіант 8
// Запуск: відкрити цей файл у VS Code і натиснути F5.

#define main lab_main          // беремо функції з лаби, але без її main()
#include "Lab_11_2.cpp"
#undef main

int passed = 0, failed = 0;

#define CHECK_EQ(expected, actual)                                   \
    if ((expected) == (actual)) passed++;                            \
    else { failed++; cout << "FAIL line " << __LINE__ << endl; }

// створює тестовий текстовий файл із заданим вмістом
void MakeFile(const char* fname, const char* text) {
    ofstream fout(fname);
    fout << text;
}

void TestCountWordsStartingWith() {
    MakeFile("test1.txt", "big   blue\nball and   a bat, Book abc");  // big, blue, ball, bat,
    ifstream f1("test1.txt");
    CHECK_EQ(4, CountWordsStartingWith(f1, 'b'));
    f1.close();

    MakeFile("test2.txt", "   no words here  ");
    ifstream f2("test2.txt");
    CHECK_EQ(0, CountWordsStartingWith(f2, 'b'));
    f2.close();

    remove("test1.txt"); remove("test2.txt");
}

int main() {
    TestCountWordsStartingWith();

    cout << "Checks passed: " << passed << ", failed: " << failed << endl;
    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
    system("pause");
    return failed == 0 ? 0 : 1;
}
