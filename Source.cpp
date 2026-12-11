#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <Windows.h>
#include <chrono>
#include <algorithm>
using namespace std;
using SearchFn = vector<int>(*)(const string&, const string&);
bool is_lower(char c) {
	if ('a' <= c && c <= 'z') {
		return true;
	}
	return false;
}
bool is_upper(char c) {
	if ('A' <= c && c <= 'Z') {
		return true;
	}
	return false;
}
char to_lower(char c) {
	if (is_upper(c)) {
		return char(c + 32);
	}
	else {
		return c;
	}
}
char to_upper(char c) {
	if (is_lower(c)) {
		return char(c - 32);
	}
	else {
		return c;
	}
}
bool is_letter(char c) {
	if (is_lower(c) || is_upper(c)) {
		return true;
	}
	return false;
}
bool is_digit(char c) {
	if ('0' <= c && c <= '9') {
		return true;
	}
	return false;
}
bool is_separator(char c) {
	if (c == '.'  || c == ',' || c == ';' || c == ':' || c == '!' ||
		c == '?'  || c == '-' || c == '"' || c == '(' || c == ')' ||
		c == '\'' || c == ' ' || c == '\t'|| c == '\n') {
		return true;
	}
	return false;
}
vector<string>splitwords(const string& s) {
	string word;
	vector<string> res;
	int n = (int)s.length();
	for (int i = 0; i < n; i++) {
		if (is_separator(s[i])) {
			if (word.size() != 0) {
				res.push_back(word);
				word = "";
			}
		}
		else {
			if (is_digit(s[i]) || is_letter(s[i])) {
				word.push_back(s[i]);

			}
		}
	}
	if (word.size() != 0) {
		res.push_back(word);
	}
	return res;
}
void cout_string(const string& s) {
	for (int i = 0; i < (int)s.length(); i++) {
		cout << s[i];
	}
	cout << endl;
}
void cout_words_in_parentheses(const vector<string>& words) {
	for (int i = 0; i < (int)words.size(); i++) {
		if (i > 0) {
			cout << ' ';
		}
		cout<< '[' << words[i] << ']';
	}
	cout << '\n';
}
void cout_words_with_spaces(const vector<string>& words) {
	for (int i = 0; i < (int)words.size(); i++) {
		if (i > 0) {
			cout << ' ';
		}
		cout << words[i];
	}
	cout << '\n';
}
string read_input() {
	string s;
	cout << "Выберите ввод строки:\nС клавиатуры (1)\nИз файла (2)" << endl;
	int choise;
	cin >> choise;
	cin.ignore();
	if (choise == 1) {
		cout << "Введите строку:" << endl;
		getline(cin, s);
	}
	if (choise == 2) {
		cout << "Введите имя файла:" << endl;
		string filename;
		cin >> filename;
		ifstream fin(filename);
		if (!fin.is_open()) {
			cerr << "Ошибка: не удалось открыть файл \"" << filename << "\"\n";
			return "";
		}
		getline(fin, s);
	}
	if (choise != 1 && choise != 2) {
		cout << "Введите ТОЛЬКО 1 или 2";
		return read_input();
	}
	return s;
}
string collapse_spaces(const string& s) {
	string res;
	bool early_space = 1;
	for (int i = 0; i < s.length(); i++) {
		if (s[i] == ' ') {
			if (!early_space && (i+1 == s.length() || !is_separator(s[i+1]))) {
				res.push_back(s[i]);
				early_space = 1;
			}
		}
		else {
			res.push_back(s[i]);
			early_space = 0;
		}
	}
	return res;
}
string collapse_sep(const string& s) {
	string res;
	bool early_sep = 0;
	int dots = 0;
	for (int i = 0; i < s.length(); i++) {
		if (is_separator(s[i])) {
			if (s[i] == '.') {
				dots += 1;
				early_sep = 1;
				if (dots == 3) {
					res += "...";
				}
			}
			else if(!early_sep) {
				res.push_back(s[i]);
				early_sep = 1;
				dots = 0;
			}
		}
		else {
			if (dots == 1 || dots == 2) {
				res.push_back('.');
			}
			res.push_back(s[i]);
			early_sep = 0;
			dots = 0;
		}
	}
	if (dots == 1 || dots == 2) {
		res.push_back('.');
    }
	return res;
} 
void fix_words(vector<string>& words){
	for (int i = 0; i < (int)words.size(); i++) {
		string& w = words[i];
		for (int j = 0; j < (int)w.length();j++) {
			char& c = w[j];
			if (j == 0) {
				c=to_upper(c);
			}
			else {
				c=to_lower(c);
			}
		}
	}
}
vector<string> reverse_words(vector<string>& words) {
	vector<string> res;
	for (int i = (int)words.size()-1; i >=0; i--) {
		res.push_back(words[i]);
	}
	return res;
}
bool secondword_more(string a, string b) {
	int n;
	if (a.length() <= b.length()) {
		n = (int)a.length();
	}
	else {
		n = (int)b.length();
	}
	for (int i = 0; i < n; i++) {
		if (a[i] < b[i]) {
			return 1;
		}
		else if (a[i] > b[i]) {
			return 0;
		}
	}
	if (a.length() <= b.length()) {
		return 1;
	}
	else {
		return 0;
	}
}
vector<string> insertion_sort(vector<string> words) {
	for (int i = 0; i < words.size();i++) {
		string key = words[i];
		int j = i - 1;
		while (j >= 0 && secondword_more(key, words[j])) {
			words[j + 1] = words[j];
			j = j - 1;
		}
		words[j + 1] = key;
	}
	return words;
}
vector<string> words_onlywithletters(vector<string>& words) {
	vector<string> res;
	for (int i = 0; i < words.size();i++) {
		string& word = words[i];
		bool flag = 0;
		for (int j = 0; j < word.length();j++) {
			if (is_digit(word[j])) {
				flag = 1;
				break;
			}
		}
		if (flag == 0) {
			res.push_back(word);
		}
	}
	return res;
}
vector<string> words_onlywithdigits(vector<string>& words) {
	vector<string> res;
	for (int i = 0; i < words.size();i++) {
		string& word = words[i];
		bool flag = 0;
		for (int j = 0; j < word.length();j++) {
			if (!is_digit(word[j])) {
				flag = 1;
				break;
			}
		}
		if (flag == 0) {
			res.push_back(word);
		}
	}
	return res;
}
vector<string> words_with_digits_and_letters(vector<string>& words) {
	vector<string> res;
	for (int i = 0; i < words.size();i++) {
		string& word = words[i];
		bool digit = 0;
		bool letter = 0;
		for (int j = 0; j < word.length();j++) {
			if (is_digit(word[j])) {
				digit = 1;
			}
			else if (is_letter(word[j])) {
				letter = 1;
			}
			if (digit && letter) {
				res.push_back(word);
				break;
			}
		}
	}
	return res;
}
vector<string> merge_words(vector<string>& words){
	vector<string> res;
	vector<string> a = words_onlywithletters(words);
	vector<string> b = words_onlywithdigits(words);
	vector<string> c = words_with_digits_and_letters(words);
	res.insert(res.end(), a.begin(), a.end());
	res.insert(res.end(), b.begin(), b.end());
	res.insert(res.end(), c.begin(), c.end());
	return res;
}
vector<string> words_withrepeatletters(vector<string>& words) {
	vector<string> res;
	for (int i = 0; i < words.size();i++) {
		string& word = words[i];
		bool flag = 0;
		for (int j = 0; j < word.length();j++) {
			if (flag == 1) {
				break;
			}
			for (int h = j + 1; h < word.length(); h++) {
				if (word[j] == word[h]) {
					flag = 1;
					break;
				}
			}
		}
		if (flag == 1) {
			res.push_back(word);
		}
	}
	return res;
}
vector<string> words_withrepeatfirst(vector<string>& words) {
	vector<string> res;
	for (int i = 0; i < words.size();i++) {
		string& word = words[i];
		bool flag = 0;
		for (int j = 1; j < word.length();j++) {
			if (is_letter(word[0])) {
				if (word[0] == to_upper(word[j])) {
					flag = 1;
					break;
				}
			}
			else if (word[0] == word[j]) {
				flag = 1;
				break;
			}
		}
		if (flag == 1) {
			res.push_back(word);
		}
	}
	return res;
}
vector<string> words_replacefirst(vector<string>& words) {
	vector<string> res;
	for (int i = 0; i < words.size();i++) {
		string word = words[i];
		word[0] = to_upper(word[0]);
		res.push_back(word);
	}
	return res;
}
vector<int> words_k(vector<string>& words) {
	vector<int> res;
	for (int i = 0; i < words.size();i++) {
		string& word = words[i];
		res.push_back((int)word.length());
	}
	return res;
}
bool char_in_str(string s, char c) {
	for (char h : s) {
		if (h == c) {
			return true;
		}
	}
	return false;
}
vector<string> delete_symbols(vector<string>& words) {
	cout << "Введите набор символов которые хотите удалить из строки" << endl;
	string s;
	cin >> s;
	vector<string> res;
	for (int i = 0; i < words.size();i++) {
		string& word = words[i];
		string resword;
		for (int j = 0; j < word.length();j++) {
			if (!char_in_str(s,word[j])) {
				resword += word[j];
			}
		}
		res.push_back(resword);
	}
	return res;
}
vector<string> words_replacedigit(vector<string>& words) {
	vector<string> res;
	for (int i = 0; i < words.size();i++) {
		string word = words[i];
		for (int j = 0; j < word.length();j++) {
			if (is_digit(word[j]) && word[j]!='0') {
				word[j] = 'a' + (word[j] - '0') - 1;
			}
		}
		res.push_back(word);
	}
	return res;
}
vector<string> words_digit_end(vector<string>& words) {
	vector<string> res;
	for (int i = 0; i < words.size(); i++) {
		string letters;
		string digits;
		string& word = words[i];
		string resword;
		for (int j = 0; j < word.length(); j++) {
			if (is_letter(word[j])) {
				letters += word[j];
			}
			else {
				digits += word[j];
			}
		}
		resword = letters + digits;
		res.push_back(resword);
	}
	return res;
}
void cout_vertically(vector<string>& words) {
	vector<string> res;
	for (int i = 0; i < words.size();i++) {
		string& word = words[i];
		for (int j = 0; j < word.length();j++) {
			cout << word[j] << endl;
		}
	}
}
void cout_in_column(vector<string>& words) {
	vector<string> res;
	int maxk = 0;
	for (int i = 0; i < words.size();i++) {
		if (maxk < (int)words[i].length()) {
			maxk = (int)words[i].length();
		}
	}
	int col;
	if (words.size() < 10) {
		col = 2;
	}
	else {
		col = 3;
	}
	for (int i = 0; i < words.size(); i = i + col) {
		for (int j = 0; j < col;j++) {
			if (i + j < words.size()) {
				int kspace = maxk - (int)words[i + j].length();
				for (int h = 0; h < kspace;h++) {
					cout << ' ';
				}
				cout << words[i + j] << " ";
			}
		}
		cout << endl;
	}
}
vector<int> linelly_search(const string& s, const string& ser) {
	vector<int> res;
	int n = (int)ser.length();
	int m = (int)s.length();
	if (m < n) return res;
	bool flag = 0;
	for (int i = 0 ; i <= m-n; i++) {
		for (int j = i; j < n + i;j++) {
			if (s[j] == ser[j - i]) {
				flag = 1;
			}
			else {
				flag = 0;
				break;
			}
		}
		if (flag == 1) {
			res.push_back(i);
		}

	}
	return res;
}
vector <int> computeLPSArray(const string& pat) {
	int m = (int)pat.size();
	vector<int> lps(m);
	int len = 0;
	lps[0] = 0;
	int i = 1;
	
	while (i < m) {
		if (pat[i] == pat[len]) {
			len++;
			lps[i] = len;
			i++;
		}
		else {
			if (len != 0) {
				len = lps[len - 1];
			}
			else {
				lps[i] = 0;
				i++;
			}
		}
	}
	return lps;
}
vector<int> KMPSearch(const string& txt, const string& pat) {
	vector<int> res;
	int n = (int)txt.size();
	int m = (int)pat.size();
	vector<int> lps = computeLPSArray(pat);
	int i = 0; //индекс txt
	int j = 0; //индекс pat
	while (i < n) {
		if (pat[j] == txt[i]) {
			i++;
			j++;
		}
		if (j == m) {
			res.push_back(i - j);
			j = lps[j - 1];
		}
		else if (i < n && pat[j] != txt[i]) {
			if (j != 0) {
				j = lps[j - 1];
			}
			else {
				i++;
			}
		}
	}
	return res;
}
vector<int> buildBadCharTable(const string& pattern) {
	vector<int> badChar(256, -1); // Инициализируем значением -1 для всех символов
	for (int i = 0; i < pattern.size(); i++) {
		badChar[(unsigned char)pattern[i]] = i; // Записываем последнее вхождение символа
	}
	return badChar;
}

// Функция поиска по алгоритму Бойера-Мура
vector<int> boyerMooreSearch(const string& text, const string& pattern) {
	vector<int> res;
	int n = (int)text.size();
	int m = (int)pattern.size();

	if (m == 0) {
		cout << "Шаблон пустой." << endl;

	}

	vector<int> badChar = buildBadCharTable(pattern);

	int s = 0; // Сдвиг шаблона
	while (s <= n - m) {
		int j = m - 1;

		// Двигаемся справа налево по шаблону
		while (j >= 0 && pattern[j] == text[s + j]) {
			j--;
		}

		if (j < 0) {
			res.push_back(s);
			// Можно продолжить поиск сдвигом на 1, чтобы найти все вхождения
			s += (s + m < n) ? m - badChar[(unsigned char)text[s + m]] : 1;
		}
		else {
			// Вычисляем сдвиг на основе правила "плохого символа"
			int shift = max(1, j - badChar[(unsigned char)text[s + j]]);
			s += shift;
		}
	}
	return res;
}
pair<vector<int>,double> time(SearchFn func, const string& text, const string& pattern) {
	vector<int> positions;
	auto start = chrono::steady_clock::now();
	positions = func(text, pattern);
	auto end = chrono::steady_clock::now();
	double total = chrono::duration<double, nano>(end - start).count();
	int n;
	if (total > 1.0) {
		n = 1;
	}
	else {
		n = 1000;
	}
	start = chrono::steady_clock::now();
	for (int i = 0; i < n; i++) {
		positions = func(text, pattern);
	}
	end = chrono::steady_clock::now();
	total = chrono::duration<double, nano>(end - start).count();
	double time = total / n;
	return { positions, time };
}
void cout_pair(pair<vector<int>, double> it) {
	cout << "Индексы:" << endl;
	for (int p : it.first) cout << "[" << p << "] ";
	cout << "\nВремя выволнения алгоритма: ";
	cout << it.second;
}
bool str_in_vector(vector<string> s, string c) {
	for (string h : s) {
		if (h == c) {
			return true;
		}
	}
	return false;
}
vector<string> delete_repeat_str(vector<string>& s) {
	vector<string> res;
	for (int i = 0; i < s.size(); i++) {
		if (!str_in_vector(res, s[i])) {
			res.push_back(s[i]);
		}
	}
	return res;
}
///////////////////////////////////////////////////////////////////////////
int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	string s = read_input();

	cout << "\n--- Редактирование текста ---\n";
	s = collapse_spaces(s);
	cout_string(s);

	s = collapse_sep(s);
	cout_string(s);

	cout << "Слова после обработки:\n";
	vector<string> words = splitwords(s);
	fix_words(words);
	cout_words_with_spaces(words);

	cout << "\n--- Задания на выборку ---\n";
	vector<string> res;
	cout << "Исходные слова:\n";
	cout_words_in_parentheses(words);

	cout << "1. В обратном порядке:\n";
	res = reverse_words(words);
	cout_words_in_parentheses(res);

	cout << "2. По алфавиту:\n";
	res = insertion_sort(words);
	cout_words_in_parentheses(res);

	cout << "3. Только буквы:\n";
	res = words_onlywithletters(words);
	cout_words_in_parentheses(res);

	cout << "4. С повторяющимися буквами:\n";
	res = words_withrepeatletters(words);
	cout_words_in_parentheses(res);

	cout << "5. Первая буква повторяется:\n";
	res = words_withrepeatfirst(words);
	cout_words_in_parentheses(res);

	cout << "6. Буквы, цифры, смешанные:\n";
	res = merge_words(words);
	cout_words_in_parentheses(res);

	cout << "\n--- Задания на преобразование ---\n";
	cout << "1. Первая прописная:\n";
	res = words_replacefirst(words);
	cout_words_in_parentheses(res);

	cout << "2. Длины слов:\n";
	vector<int> k;
	k = words_k(words);
	for (int p : k) cout << p << " ";
	cout << "\n";

	cout << "3. Удаление заданных символов:\n"; 
	res = delete_symbols(words);
	cout_words_in_parentheses(res);

	cout << "4. Цифры в буквы:\n"; 
	res = words_replacedigit(words);
	cout_words_in_parentheses(res);

	cout << "5. Цифры в конец:\n"; 
	res = words_digit_end(words);
	cout_words_in_parentheses(res);

	cout << "6. Вертикально:\n"; 
	cout_vertically(words);

	cout << "7. В колонки:\n"; 
	cout_in_column(words);

	cout << "\n--- Поиск подстроки ---\n";
	cout << "Введите подстроку для поиска: ";
	string pattern;
	cin >> pattern;
	pair<vector<int>, double> it;

	cout << "\nЛинейный поиск:\n";
	it = time(linelly_search, s, pattern);
	cout_pair(it);
	cout << "\n";

	cout << "\nПоиск КМП:\n";
	it = time(KMPSearch, s, pattern);
	cout_pair(it);
	cout << "\n";

	cout << "\nПоиск Бойера-Мура:\n";
	it = time(boyerMooreSearch, s, pattern);
	cout_pair(it);
	cout << "\n";

	cout << "\n--- Индивидуальное задание ---\n";
	cout << "Удаление дубликатов:\n";
	cout_string(s);
	res = delete_repeat_str(words);
	cout_words_in_parentheses(res);

	return 0;
}