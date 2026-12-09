#pragma once
//слишком легковесная структура, чтобы разделять на заголовочный и cpp-файл.
enum class TokenType {
	Number = 1, Plus, Minus, Mult, Div, Left, Right
};
struct Token {
	TokenType type;
	double value = 0.0;//Используется, только если тип - число.
	//Тут некоторое неудобство: выделяется 8 байт на поле, которое может и не использоваться ввиду типа токена.
	//Казалось бы, лучше реализовать в виде класса и совершить наследование Double:public Token, но указатель на VMT
	//всё испортит.
	inline Token() : type(TokenType::Number), value(0.0) {}
	inline Token(TokenType TT, double val=0.0) :type(TT), value(val) {
	}
};
inline bool is_operator(const Token& t) {
	return (t.type == TokenType::Plus || t.type == TokenType::Minus ||
		t.type == TokenType::Mult || t.type == TokenType::Div);
	return(false);
}
inline int priority(const Token& t) {
	if (t.type == TokenType::Plus || t.type == TokenType::Minus) {
		return(1);
	}
	if (t.type == TokenType::Mult || t.type == TokenType::Div) {
		return(2);
	}
}
