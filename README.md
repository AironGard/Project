[README.md](https://github.com/user-attachments/files/24622045/README.md)
# Перемещение робота по многомерному массиву
## Реализация на C++
Программа моделирует движение робота по двумерной карте, учитывая препятствия и команды пользователя.
Функционал :
- ✅ Задание размеров карты. 
- ✅ Добавление препятствий(стены, ловушки, цель). 
- ✅ Управление роботом(вперёд, назад, поворот) .
- ✅ Проверка столкновений с препятствиями. 

Этапы выполнения :
- Создать двумерный массив для представления карты. 
- Реализовать ввод и размещение препятствий. 
- Разработать алгоритм передвижения робота. 
- Оптимизировать код и провести тестирование


## Структура кода 
данный код состоит из: 
1. Модуль управления полем (Field Module):
```ruby
// Создание и управление игровым полем
char** arrCreator(char ROW, char COL);      // Создание
char** arrSet(char** arr, char ROW, char COL); // Инициализация
void arrOutput(char** arr, char ROW, char COL); // Отображение
void removeArr(char** arr, char ROW, char COL); // Удаление
```
2. Модуль контента (Content Module):
```ruby
// Размещение объектов на поле
char** arrRegion(char** arr, char ROW, char COL); // Границы
char** arrTrap(char** arr, char ROW, char COL);   // Ловушки
char** arrPoint(char** arr, char ROW, char COL);  // Цель
```
3. Модуль игры
```ruby
// Игровая логика
char** RobotSpawn(char** arr, char ROW, char COL, char robot);
// Содержит:
// - Главный игровой цикл
// - Обработку ввода
// - Движение робота
// - Проверку условий
// - Обновление состояния
```

Поток управления:

<img width="278" height="797" alt="image" src="https://github.com/user-attachments/assets/eaeac7a7-a254-4dd0-9f38-e3fe1459a9ea" />

