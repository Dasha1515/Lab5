#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

//перечисление для жестов игры
enum Gesture {
    ROCK,
    SCISSORS,
    PAPER,
    LIZARD,
    SPOCK
};

//класс для хранения массива строк
class StringArray {
private:
    static const int MAX_SIZE = 10;
    string data[MAX_SIZE];
    int size;
    
public:
    StringArray() : size(0) {} //конструктор
    
    //добавление элемента в конец
    void push_back(const string& value) {
        if (size < MAX_SIZE) {
            data[size++] = value;
        }
    }
    //проверка на пустоту
    bool empty() const {
        return size == 0;
    }
    
    int getSize() const {
        return size;
    }
    
    string& operator[](int index) {
        return data[index];
    }
    
    const string& operator[](int index) const {
        return data[index];
    }
    
    void clear() {
        size = 0;
    }
};

//класс для управления наблюдателями
class ObserverArray {
private:
    static const int MAX_OBSERVERS = 5;
    class GameObserver* observers[MAX_OBSERVERS]; //массив указателей на наблюдателей
    int size;
    
public:
    ObserverArray() : size(0) {}
    
    void addObserver(GameObserver* observer) {
        if (size < MAX_OBSERVERS) {
            observers[size++] = observer;
        }
    }
    
    int getSize() const {
        return size;
    }
    
    GameObserver* getObserver(int index) {
        if (index >= 0 && index < size) { //проверка границ
            return observers[index]; //возрат уазателя на наблюдат.
        }
        return nullptr;
    }
};

//абстрактный класс стратегии хода 
class MoveStrategy {
public:
    virtual ~MoveStrategy() {}
    virtual Gesture makeMove() = 0; //метод для выполнения хода
    virtual string getStrategyName() const = 0;
};

//стратегия для человеческого игрока
class HumanMoveStrategy : public MoveStrategy {
public:
    Gesture makeMove() override {
        int choice;
        cout << "Ваш ход (1-Камень, 2-Ножницы, 3-Бумага, 4-Ящерица, 5-Спок): ";
        cin >> choice;
        
        while (choice < 1 || choice > 5) {
            cout << "Неверный выбор! Введите число от 1 до 5: ";
            cin >> choice;
        }
        
        return static_cast<Gesture>(choice - 1); //ввод в значение перечисления
    }
    
    string getStrategyName() const override { return "Человек"; } //получение имени стратегии
};

//стратегия для случайных ходов
class RandomMoveStrategy : public MoveStrategy {
public:
    Gesture makeMove() override { //метод выполнения случайного хода
        return static_cast<Gesture>(rand() % 5);
    }
    
    string getStrategyName() const override { return "Случайный"; }
};

//абстрактный класс наблюдателя за игрой
class GameObserver {
public:
    virtual ~GameObserver() {}
    virtual void onRoundStart(int round) = 0;
    virtual void onPlayerMove(const string& player, Gesture move) = 0;
    virtual void onRoundResult(const StringArray& winners) = 0;
    virtual void onGameEnd(const string& winner) = 0;
};

//консольный наблюдатель для вывода информации
class ConsoleObserver : public GameObserver {
public:
    void onRoundStart(int round) override {
        cout << "\n--- Раунд " << round << " ---\n";
    }
    
    void onPlayerMove(const string& player, Gesture move) override {
        string moveNames[] = {"Камень", "Ножницы", "Бумага", "Ящерица", "Спок"};
        cout << player << ": " << moveNames[move] << endl;
    }
    
    void onRoundResult(const StringArray& winners) override {
        if (!winners.empty()) {
            cout << "Победители: ";
            for (int i = 0; i < winners.getSize(); i++) {
                cout << winners[i] << " ";
            }
            cout << endl;
        } else {
            cout << "Ничья" << endl;
        }
    }
    
    void onGameEnd(const string& winner) override {
        cout << "\nПобедитель игры: " << winner << "!\n";
    }
};

//фабрика для создания стратегий
class PlayerFactory {
public:
    static MoveStrategy* createStrategy(const string& type) { //создание стратегий по типу
        if (type == "human") return new HumanMoveStrategy();
        if (type == "random") return new RandomMoveStrategy();
        return new RandomMoveStrategy(); //по умолчанию
    }
};

//класс игрока
class Player {
private:
    string name;
    MoveStrategy* strategy;
    int wins;
    
public:
    //конструктор игрока
    Player(const string& playerName, MoveStrategy* moveStrategy) 
        : name(playerName), strategy(moveStrategy), wins(0) {}
    
    ~Player() {
        delete strategy;
    }
    
    string getName() const { return name; } //получение имени игрока
    
    Gesture makeMove() { //выполнение хода
        return strategy->makeMove(); //делегирование стратегии
    }
    
    void addWin() { wins++; }
    
    int getWins() const { return wins; }
    
    //получение имени стратегии
    string getStrategyName() const {
        return strategy->getStrategyName();
    }
};

//класс для управления массивом игроков
class PlayerArray {
private:
    static const int MAX_PLAYERS = 3;
    Player* players[MAX_PLAYERS];
    int size;
    
public:
    PlayerArray() : size(0) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            players[i] = nullptr;
        }
    }
    
    ~PlayerArray() {
        for (int i = 0; i < size; i++) {
            delete players[i];
        }
    }
    
    void addPlayer(Player* player) {
        if (size < MAX_PLAYERS) {
            players[size++] = player;
        }
    }
    //полученное количество игроков
    int getSize() const {
        return size;
    }
    //получение игроков по индексу
    Player* getPlayer(int index) {
        if (index >= 0 && index < size) {
            return players[index];
        }
        return nullptr;
    }
};

//основной класс игры
class RockPaperScissorsLizardSpock {
private:
    PlayerArray players;
    ObserverArray observers;
    
    //матрица побед: [атакующий][защищающийся]
    bool victoryMatrix[5][5] = {
        {false, true,  false, true,  false},  //камень
        {false, false, true,  true,  false},  //ножницы
        {true,  false, false, false, true},   //бумага
        {false, false, true,  false, true},   //ящерица
        {true,  true,  false, false, false}   //спок
    };
    
public:
    RockPaperScissorsLizardSpock() {
        //создание игроков с разными стратегиями
        players.addPlayer(new Player("Игрок", PlayerFactory::createStrategy("human")));
        players.addPlayer(new Player("Компьютер 1", PlayerFactory::createStrategy("random")));
        players.addPlayer(new Player("Компьютер 2", PlayerFactory::createStrategy("random")));
        
        observers.addObserver(new ConsoleObserver());
    }
    
    ~RockPaperScissorsLizardSpock() {
        for (int i = 0; i < observers.getSize(); i++) {
            delete observers.getObserver(i);
        }
    }
    
    void playGame() {
        cout << "=== Камень-Ножницы-Бумага-Ящерица-Спок ===\n";
        
        //игра состоит из 3 раундов
        for (int round = 1; round <= 3; round++) {
            playRound(round);
        }
        
        endGame();
    }
    
private:
    void playRound(int round) {
        //уведомление наблюдателей о начале раунда
        for (int i = 0; i < observers.getSize(); i++) {
            observers.getObserver(i)->onRoundStart(round);
        }
        
        Gesture moves[3];
        //получение ходов от всех игроков
        for (int i = 0; i < players.getSize(); i++) {
            Player* player = players.getPlayer(i);
            moves[i] = player->makeMove();
            
            //уведомление наблюдателей о ходе игрока
            for (int j = 0; j < observers.getSize(); j++) {
                observers.getObserver(j)->onPlayerMove(player->getName(), moves[i]);
            }
        }
        
        //определение победителей раунда
        StringArray winners = determineWinners(moves);
        
        //уведомление наблюдателей о результате раунда
        for (int i = 0; i < observers.getSize(); i++) {
            observers.getObserver(i)->onRoundResult(winners);
        }
        
        //начисление побед победителям
        for (int i = 0; i < winners.getSize(); i++) {
            for (int j = 0; j < players.getSize(); j++) {
                Player* player = players.getPlayer(j);
                if (player->getName() == winners[i]) {
                    player->addWin(); //увеличение счетчика
                }
            }
        }
        
        displayScores(); //отражение текущего
    }
    
    //метод определения победителя раунда
    StringArray determineWinners(Gesture moves[3]) {
        StringArray winners;
        
        //поиск абсолютного победителя (кто победил всех остальных)
        for (int i = 0; i < 3; i++) {
            bool beatsAll = true;
            for (int j = 0; j < 3; j++) {
                if (i != j && !victoryMatrix[moves[i]][moves[j]]) {
                    beatsAll = false;
                    break;
                }
            }
	    //нашли победителя
            if (beatsAll) {
                winners.push_back(players.getPlayer(i)->getName());
                return winners; //нашли абсолютного победителя
            }
        }
        
        //подсчет очков для каждого игрока
        int scores[3] = {0};
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (i != j && victoryMatrix[moves[i]][moves[j]]) {
                    scores[i]++;
                }
            }
        }
        
        //поиск максимального количества очков
        int maxScore = 0;
        for (int i = 0; i < 3; i++) {
            if (scores[i] > maxScore) {
                maxScore = scores[i];
            }
        }
        
        //если все набрали 0 очков - ничья
        if (maxScore == 0) {
            return winners;
        }
        
        //добавление игроков с максимальным количеством очков
        for (int i = 0; i < 3; i++) {
            if (scores[i] == maxScore) {
                winners.push_back(players.getPlayer(i)->getName());
            }
        }
        
        return winners;
    }
    
    void endGame() {
        cout << "\n--- Игра завершена ---\n";
        
        string gameWinner = determineGameWinner();
        
        //уведомление наблюдателей о завершении игры
        for (int i = 0; i < observers.getSize(); i++) {
            observers.getObserver(i)->onGameEnd(gameWinner);
        }
    }
    
    string determineGameWinner() {
        int maxWins = -1;
        string winner = "Ничья";
        int winnersCount = 0;
        
        //поиск максимального количества побед
        for (int i = 0; i < players.getSize(); i++) {
            Player* player = players.getPlayer(i);
            if (player->getWins() > maxWins) {
                maxWins = player->getWins(); //обновление максимума
            }
        }
        
        //подсчет игроков с максимальным количеством побед
        for (int i = 0; i < players.getSize(); i++) {
            Player* player = players.getPlayer(i);
            if (player->getWins() == maxWins) {
                winnersCount++;
                winner = player->getName(); //запоминаем имя
            }
        }
        
        //если несколько игроков с максимальным количеством побед - ничья
        return (winnersCount == 1) ? winner : "Ничья";
    }
    
    void displayScores() {
        cout << "Счет: ";
        for (int i = 0; i < players.getSize(); i++) {
            Player* player = players.getPlayer(i);
            cout << player->getName() << "(" << player->getWins() << ") ";
        }
        cout << endl;
    }
};

//функция для отображения правил игры
void displayRules() {
    cout << "\nПравила игры:\n";
    cout << "Камень побеждает: Ножницы и Ящерицу\n";
    cout << "Ножницы побеждают: Бумагу и Ящерицу\n";
    cout << "Бумага побеждает: Камень и Спока\n";
    cout << "Ящерица побеждает: Бумагу и Спока\n";
    cout << "Спок побеждает: Камень и Ножницы\n";
}

int main() {
    srand(time(0)); //инициализация генератора случайных чисел
    
    int choice;
    
    do {
        //главное меню игры
        cout << "\n========================\n";
        cout << "    Камень-Ножницы-Бумага\n";
        cout << "        Ящерица-Спок\n";
        cout << "========================\n";
        cout << "1. Начать игру\n";
        cout << "2. Правила\n";
        cout << "3. Выход\n";
        cout << "========================\n";
        cout << "Выбор: ";
        cin >> choice;
        
        switch(choice) {
            case 1: {
                cout << "\n";
                RockPaperScissorsLizardSpock game;
                game.playGame();
                break;
            }
            case 2: {
                displayRules();
                break;
            }
            case 3: {
                cout << "\nВыход из игры.\n";
                break;
            }
            default: {
                cout << "\nНеверный выбор.\n";
                break;
            }
        }
        
        if (choice != 3) {
            cout << "\nНажмите Enter для продолжения...";
            cin.ignore();
            cin.get();
        }
        
    } while (choice != 3);
    
    return 0;
}
