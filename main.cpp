#include <iostream>
#include <string>

// Клас File — описує один файл
class File {
private:
    std::string name_;        // назва
    long long size_;          // розмір у байтах
    std::string date_;        // дата зміни (ДД.ММ.РРРР)
    std::string extension_;   // розширення

public:
    File()
        : name_(""), size_(0), date_("01.01.2025"), extension_("") {}

    File(const std::string& name, long long size,
         const std::string& date, const std::string& extension)
        : name_(name), size_(size), date_(date), extension_(extension) {}

    ~File() {}

    void setName(const std::string& name) { name_ = name; }
    void setSize(long long size) { size_ = size; }
    void setDate(const std::string& date) { date_ = date; }
    void setExtension(const std::string& extension) { extension_ = extension; }

    void setData(const std::string& name, long long size,
                 const std::string& date, const std::string& extension) {
        name_ = name;
        size_ = size;
        date_ = date;
        extension_ = extension;
    }

    std::string getName() const { return name_; }
    long long getSize() const { return size_; }
    std::string getDate() const { return date_; }
    std::string getExtension() const { return extension_; }

    void printInfo() const {
        std::cout << "  Назва: " << name_ << "." << extension_
                  << " | Розмір: " << size_ << " байт"
                  << " | Дата зміни: " << date_ << "\n";
    }
};

// Клас Catalog — містить масив файлів (композиція)
class Catalog {
private:
    std::string catalogName_;
    File* files_;
    int capacity_;
    int count_;

public:
    Catalog(const std::string& name, int capacity)
        : catalogName_(name), capacity_(capacity), count_(0) {
        files_ = new File[capacity_];
    }

    ~Catalog() {
        delete[] files_;
        std::cout << "[~Catalog] Каталог \"" << catalogName_ << "\" знищено\n";
    }

    void setCatalogName(const std::string& name) { catalogName_ = name; }
    std::string getCatalogName() const { return catalogName_; }
    int getCount() const { return count_; }

    bool addFile(const File& file) {
        if (count_ >= capacity_) {
            std::cout << "Каталог заповнений!\n";
            return false;
        }
        files_[count_] = file;
        ++count_;
        return true;
    }

    void printAll() const {
        std::cout << "\n=== Каталог: " << catalogName_ << " (" << count_ << " файлів) ===\n";
        for (int i = 0; i < count_; ++i) {
            std::cout << (i + 1) << ".";
            files_[i].printInfo();
        }
    }

    void findByExtension(const std::string& ext) const {
        std::cout << "\nПошук файлів з розширенням ." << ext << ":\n";
        bool found = false;
        for (int i = 0; i < count_; ++i) {
            if (files_[i].getExtension() == ext) {
                files_[i].printInfo();
                found = true;
            }
        }
        if (!found) {
            std::cout << "  Файлів з таким розширенням не знайдено.\n";
        }
    }

    void findByName(const std::string& name) const {
        std::cout << "\nПошук файлу \"" << name << "\":\n";
        bool found = false;
        for (int i = 0; i < count_; ++i) {
            if (files_[i].getName() == name) {
                files_[i].printInfo();
                found = true;
            }
        }
        if (!found) {
            std::cout << "  Файл не знайдено.\n";
        }
    }

    long long totalSize() const {
        long long sum = 0;
        for (int i = 0; i < count_; ++i) {
            sum += files_[i].getSize();
        }
        return sum;
    }
};

int main() {
    int capacity = 0;
    std::cout << "Введіть максимальну кількість файлів у каталозі: ";
    std::cin >> capacity;

    if (capacity <= 0) {
        std::cout << "Некоректне значення.\n";
        return 1;
    }

    Catalog catalog("Documents", capacity);

    int n = 0;
    std::cout << "Скільки файлів додати (не більше " << capacity << "): ";
    std::cin >> n;

    if (n > capacity) n = capacity;

    for (int i = 0; i < n; ++i) {
        std::string name, date, ext;
        long long size;

        std::cout << "\nФайл #" << (i + 1) << ":\n";
        std::cout << "  Назва (без розширення): ";
        std::cin >> name;
        std::cout << "  Розширення (напр. txt): ";
        std::cin >> ext;
        std::cout << "  Розмір (байт): ";
        std::cin >> size;
        std::cout << "  Дата зміни (ДД.ММ.РРРР): ";
        std::cin >> date;

        File f(name, size, date, ext);
        catalog.addFile(f);
    }

    catalog.printAll();

    std::cout << "\nЗагальний розмір файлів: " << catalog.totalSize() << " байт\n";

    std::string searchExt;
    std::cout << "\nВведіть розширення для пошуку: ";
    std::cin >> searchExt;
    catalog.findByExtension(searchExt);

    std::string searchName;
    std::cout << "\nВведіть назву файлу для пошуку: ";
    std::cin >> searchName;
    catalog.findByName(searchName);

    std::cout << "\nЗавершення програми:\n";
    return 0;
}
