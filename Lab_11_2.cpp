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
void WaitForEnter();

int main()
{
    string fname;
    cout << "Enter text file name: ";
    cin >> fname;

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

// очікування натискання Enter, щоб вікно консолі не закривалося
void WaitForEnter()
{
    cin.clear();                                            // скидаємо можливі помилки потоку
    cin.ignore(numeric_limits<streamsize>::max(), '\n');    // прибираємо залишок рядка після вводу
    cout << "Press Enter to exit...";
    cin.get();
}
