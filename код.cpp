#include <fstream> 
#include <iostream>
#include <clocale>
#include <string> 
#include <vector>
#include <windows.h>

struct Transaction
{
	std::string date = " ";
	std::string category = " ";
	double sum = 0.0;
};
struct ExpenceTracker
{
	Transaction transaction[100];
	int count = 0;
	int newLines = count;
};
int Menu();
void add(ExpenceTracker& tracker);
void look(ExpenceTracker& tracker);
void total(ExpenceTracker& tracker);
int saveToFile(ExpenceTracker& tracker);
int readToFile(ExpenceTracker& tracker);
int main()
{
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	ExpenceTracker tracker;
	readToFile(tracker);
	while (true)
	{
		switch (Menu())
		{
		case 1:
			add(tracker);
			
			break;

		case 2:
			look(tracker);
			break;

		case 3:
			total(tracker);
			break;

		case 4:
			std::cout << "до свидания!";
			saveToFile(tracker);
			return 0;

		}
		
	}



	return 0;
}

int Menu()
{
	int a = 0;
	std::cout << "Выбирете функцию: \n" << "1 - добавить\n" << "2 - посмотреть\n" << "3 - сумма всех трат\n" << "4 - выход\n";
	while (!(std::cin >> a))
	{
		std::cin.clear();
		while (std::cin.get() != '\n')
		{
			continue;
		}
		std::cout << "неправильный ввод, введите заново: ";
	}
	return a;
}
void add(ExpenceTracker& tracker)
{
	if (tracker.count < 100)
	{
		std::cout << "Введите дату, категорию и сумму через пробел в формате: 01.01.2026 еда 500.99 " << "\n";
		std::cin >> tracker.transaction[tracker.count].date;
		std::cin >> tracker.transaction[tracker.count].category;
		std::cin >> tracker.transaction[tracker.count].sum;
		tracker.count++;
		
	}
	else
		std::cout << "масто переполненно!";
}
void look(ExpenceTracker& tracker)
{
	for (int i = 0; i < tracker.count; i++)
	{
		std::cout << "\n\tдата: " << tracker.transaction[i].date << "\n";
		std::cout << "\tкатегория: " << tracker.transaction[i].category << "\n";
		std::cout << "\tсумма: " << tracker.transaction[i].sum << "\n";
	}
}
void total(ExpenceTracker& tracker)
{
	double total = 0;
	for (int i = 0; i < tracker.count; i++)
	{
		total += tracker.transaction[i].sum;
	}
	std::cout << "сумма: " << total << "\n";
}
int saveToFile(ExpenceTracker& tracker)
{

	std::ofstream out("расходы.txt" , std::ios::app);

	if (!out.is_open())
	{
		std::cout << "ошибка записи в файл";
		return 1;
	}
	//out << tracker.transaction[tracker.count - 1].date << " " << tracker.transaction[tracker.count - 1].category << " " << tracker.transaction[tracker.count - 1].sum << "\n";
	for (int i = 0; i + tracker.newLines != tracker.count ; i++)
	{
		out << tracker.transaction[tracker.newLines + i].date << " " << tracker.transaction[tracker.newLines + i].category << " " << tracker.transaction[tracker.newLines + i].sum << "\n";
	}
	out.close();
	return 0;
}
int readToFile(ExpenceTracker& tracker)
{
	std::ifstream in("расходы.txt");

	if (!in.is_open())
	{
		std::cout << "ошибка чтения файла";
		return 1;
	}
	while (in >> tracker.transaction[tracker.count].date >> tracker.transaction[tracker.count].category >> tracker.transaction[tracker.count].sum)
	{
		tracker.count++;
		if (tracker.count >= 100)
			break;
	}
	in.close();
	return 0;
}