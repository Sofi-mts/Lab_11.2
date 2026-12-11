// Lab_11_2.cpp
// Лабораторна робота № 11.2. Пошук слів у текстовому файлі.
// Варіант 8.
// Виконала: Кучер Софія.
//
// Дано текстовий файл t.
// Групи символів, відокремлені пробілами (одним або кількома) і які не містять
// пробілів, будемо називати словами. Знайти кількість слів, які починаються
// з букви "b".

#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

int  CountWordsStartingWith(ifstream& fin, const char letter);
string AddTxtExtension(const string& fname);
void WaitForEnter();

int main()
{
    string fname;
    cout << "Enter text file name (without .txt): ";
    cin >> fname;
    fname = AddTxtExtension(fname);          // t -> t.txt

    ifstream fin(fname);                     // відкриваємо файл для читання
    if (!fin)
    {
        cout << "Error: cannot open file \"" << fname << "\"" << endl;
        WaitForEnter();
        return 1;
    }

    cout << "Number of words starting with 'b': "
         << CountWordsStartingWith(fin, 'b') << endl;
    fin.close();

    WaitForEnter();
    return 0;
}

// повертає кількість слів файлу, які починаються з символу letter;
// слово – група символів між пробілами (кінець рядка теж розділяє слова)
int CountWordsStartingWith(ifstream& fin, const char letter)
{
    int    k = 0;
    string word;
    while (fin >> word)          // оператор >> зчитує чергове слово, пропускаючи пробіли
        if (word[0] == letter)
            k++;
    return k;
}

// додає до імені файлу розширення ".txt", якщо розширення не вказане
// (наприклад, "t" -> "t.txt"; "t.txt" та "data.dat" залишаються без змін)
string AddTxtExtension(const string& fname)
{
    size_t slash = fname.find_last_of("/\\");                 // початок імені після шляху
    size_t dot   = fname.find_last_of('.');
    if (dot == string::npos || (slash != string::npos && dot < slash))
        return fname + ".txt";                                  // крапки в імені немає
    return fname;
}

// очікування натискання Enter, щоб вікно консолі не закривалося
void WaitForEnter()
{
    cin.clear();                                            // скидаємо можливі помилки потоку
    cin.ignore(numeric_limits<streamsize>::max(), '\n');    // прибираємо залишок рядка після вводу
    cout << "Press Enter to exit...";
    cin.get();
}
