#include "Error.h"
namespace Error {
	ERROR errors[ERROR_MAX_ENTRY] = {
		ERROR_ENTRY(0, "Недопустимый код ошибки"),
		ERROR_ENTRY(1, "Системный сбой"),
		ERROR_ENTRY_NODEF(2), ERROR_ENTRY_NODEF(3), ERROR_ENTRY_NODEF(4), ERROR_ENTRY_NODEF(5), ERROR_ENTRY_NODEF(6), ERROR_ENTRY_NODEF(7), ERROR_ENTRY_NODEF(8), ERROR_ENTRY_NODEF(9), ERROR_ENTRY_NODEF10(10), ERROR_ENTRY_NODEF10(20), ERROR_ENTRY_NODEF10(30), ERROR_ENTRY_NODEF10(40), ERROR_ENTRY_NODEF10(50), ERROR_ENTRY_NODEF10(60), ERROR_ENTRY_NODEF10(70), ERROR_ENTRY_NODEF10(80), ERROR_ENTRY_NODEF10(90), ERROR_ENTRY(100, "Параметр -in должен быть задан"), ERROR_ENTRY_NODEF(101), ERROR_ENTRY_NODEF(102), ERROR_ENTRY_NODEF(103), ERROR_ENTRY(104, "Превышена длина входного параметра"), ERROR_ENTRY_NODEF(105), ERROR_ENTRY_NODEF(106), ERROR_ENTRY_NODEF(107), ERROR_ENTRY_NODEF(108), ERROR_ENTRY_NODEF(109), ERROR_ENTRY(110, "Ошибка при открытии файла с исходным кодом (-in)"), ERROR_ENTRY(111, "Недопустимый символ в исходном коде"), ERROR_ENTRY(112, "Ошибка при создании файла протокола (-log)"), ERROR_ENTRY_NODEF(113), ERROR_ENTRY_NODEF(114), ERROR_ENTRY_NODEF(115), ERROR_ENTRY_NODEF(116), ERROR_ENTRY_NODEF(117), ERROR_ENTRY_NODEF(118), ERROR_ENTRY_NODEF(119), ERROR_ENTRY_NODEF10(120), ERROR_ENTRY_NODEF10(130), ERROR_ENTRY_NODEF10(140), ERROR_ENTRY_NODEF10(150), ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170), ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190), ERROR_ENTRY(200, "Неизвестная лексема"), ERROR_ENTRY(201, "Превышен максимальный размер таблицы лексем"),ERROR_ENTRY(202, "Превышен максимальный размер таблицы идентификаторов"),ERROR_ENTRY(203, "Незакрытый строковый/символьный литерал"), ERROR_ENTRY(204, "Превышен размер строки"), ERROR_ENTRY_NODEF(205), ERROR_ENTRY_NODEF(206), ERROR_ENTRY_NODEF(207), ERROR_ENTRY_NODEF(208), ERROR_ENTRY_NODEF(209), ERROR_ENTRY_NODEF10(210),ERROR_ENTRY_NODEF10(220),ERROR_ENTRY_NODEF10(230),ERROR_ENTRY_NODEF10(240), ERROR_ENTRY_NODEF10(250), ERROR_ENTRY_NODEF10(260), ERROR_ENTRY_NODEF10(270), ERROR_ENTRY_NODEF10(280), ERROR_ENTRY_NODEF10(290), ERROR_ENTRY_NODEF100(300), ERROR_ENTRY_NODEF100(400), ERROR_ENTRY_NODEF100(500),
		  ERROR_ENTRY(600, "Неверная структура программы"), ERROR_ENTRY(601, "Неверная структура инструкций главного блока программы"), ERROR_ENTRY(602, "Нарушена структура конструкции сундук"), ERROR_ENTRY(603, "Нарушена структура в ветви конструкции сундук"), ERROR_ENTRY(604, "Ошибка в выражении"), ERROR_ENTRY(605, "Ошибка в списке аргументов функции"), ERROR_ENTRY(606, "Ошибка в иснтрукции"), ERROR_ENTRY(607, "Ошибка возвращения значения"), ERROR_ENTRY(608, "Повторное объявление переменной"), ERROR_ENTRY(609, "Главный блок Мир() должен быть объявлен один раз"), ERROR_ENTRY(610, "Использование конструкции сундук к нецелочисленному типу(кубит)"),ERROR_ENTRY(611, "Использование унарных операций не к кубит"), ERROR_ENTRY(612, "Дублирование ячейки с один значением"), ERROR_ENTRY(613, "Несовместные типы при инициализации"), ERROR_ENTRY(614, "Использование неинициализированной переменной"), ERROR_ENTRY(615, "Превышен диапазон типа кубит"), ERROR_ENTRY(616, "Неверный тип возвращаемого значения"), ERROR_ENTRY(617,"Передан аргумент неверного типа"), ERROR_ENTRY(618, "Аргумент в функции осмотреть() некорректен"), ERROR_ENTRY_NODEF(619), ERROR_ENTRY_NODEF10(620), ERROR_ENTRY_NODEF10(630), ERROR_ENTRY_NODEF10(640),ERROR_ENTRY_NODEF10(650), ERROR_ENTRY_NODEF10(660), ERROR_ENTRY_NODEF10(670), ERROR_ENTRY_NODEF10(680), ERROR_ENTRY_NODEF10(690),  ERROR_ENTRY_NODEF100(700), ERROR_ENTRY_NODEF100(800), ERROR_ENTRY_NODEF100(900)
	};
	ERROR geterror(int id) {
		if (id < 0 || id > ERROR_MAX_ENTRY)
			id = 0;
		ERROR e = errors[id];
		return e;
	}
	ERROR geterrorin(int id, int line = -1, int col = -1) {
		ERROR e = geterror(id);
		e.inext.line = line + 1;
		e.inext.col = col;
		return e;
	}
}