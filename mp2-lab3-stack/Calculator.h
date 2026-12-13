#pragma once
#include"Token.h"
#include <iostream>
#include "stack.h"
#include <string>
#include "Cont.h"
#include <math.h>
#include <functional>
#include <map>


class Calculator {
	public:
	std::string infix, postfix;
	Container<Token> inf_cont, post_cont;
public:
	Calculator(std::string _infix):infix(_infix),postfix("") {
		inf_cont.clear();
		post_cont.clear();
	}

	//получить инфиксный контейнер
	Container<Token>& get_inf_cont() {
		return inf_cont;
	}

	//получить инфиксную строку
	std::string& get_infix() {
		return infix;
	}

	//получить постфиксный контейнер
	Container<Token>& get_post_cont() {
		return post_cont;
	}

	//получить постфиксную строку
	std::string& get_postfix() {
		return postfix;
	}

	//инфиксную строку в инфиксный контейнер
	void infix_to_cont() {
		inf_cont.resize(infix.length() + 2);
		int i = 0;
		Token _opBr;
		_opBr.Prioryty = 0;
		_opBr.type = opBr;
		_opBr.Str = "(";

		Token _clBr;
		_clBr.Prioryty = 0;
		_clBr.type = clBr;
		_clBr.Str = ")";

		inf_cont.push_back(_opBr);
		while (i < infix.length()) {
			Token t;
			if (infix[i] == '(') {
				t.type = opBr;
				t.Str = "(";
				t.Prioryty = 0;
				inf_cont.push_back(t);
				i++;
			}
			else if (infix.substr(i, 4) == "sin(") {
				t.type = Sin;
				t.Str = "sin(";
				t.Prioryty = 0;
				inf_cont.push_back(t);
				i += 4;
			}
			else if (infix.substr(i, 4) == "cos(") {
				t.type = Cos;
				t.Str = "cos(";
				t.Prioryty = 0;
				inf_cont.push_back(t);
				i += 4;
			}
			else if (infix.substr(i, 3) == "ln(") {
				t.type = Ln;
				t.Str = "ln(";
				t.Prioryty = 0;
				inf_cont.push_back(t);
				i += 3;
			}
			else if (infix.substr(i, 2) == "e(") {
				t.type = e;
				t.Str = "e(";
				t.Prioryty = 0;
				inf_cont.push_back(t);
				i += 2; 
			}
			else if (infix[i] == ')') {
				t.type = clBr;
				t.Str = ")";
				t.Prioryty = -1;
				inf_cont.push_back(t);
				i++;
			}
			else if (infix[i] == '+') {
				t.type = operation;
				t.Str = "+";
				t.Prioryty = 1;
				inf_cont.push_back(t);
				i++;
			}
			else if (infix[i] == '-') {
				t.type = operation;
				t.Str = "-";
				t.Prioryty = 1;
				inf_cont.push_back(t);
				i++;
			}
			else if (infix[i] == '*') {
				t.type = operation;
				t.Str = "*";
				t.Prioryty = 2;
				inf_cont.push_back(t);
				i++;
			}
			else if (infix[i] == '/') {
				t.type = operation;
				t.Str = "/";
				t.Prioryty = 2;
				inf_cont.push_back(t);
				i++;
			}
			else if (infix[i] == '^') {
				t.type = operation;
				t.Str = "^";
				t.Prioryty = 3;
				inf_cont.push_back(t);
				i++; 
			}
			else if ((infix[i] >= '0' && infix[i] <= '9') || infix[i] == '.') {
				char* p;
				t.type = number;
				t.Val = strtod(&infix[i], &p);
				int delta = p - &infix[i];
				t.Str = infix.substr(i, delta);
				i += delta;
				inf_cont.push_back(t);
			}
			else if (infix[i] >= 'a' && infix[i] <= 'z') {
				t.type = variable;
				t.Str = infix[i];
				i++;
				inf_cont.push_back(t);
			}
			else {
				i++;
			}
		}
		inf_cont.push_back(_clBr);
	}


	//перевод в постфиксный контейнер из инфиксного контейнера
	void infix_cont_to_postfix_cont() {
		TDynamicStack<Token>operation_stack;
		for (int i = 0; i < inf_cont.getsize(); i++) {
			//если число, то сразу кладем в стек
			if (inf_cont[i].type == number) {
				post_cont.push_back(inf_cont[i]);
			}
			//если не число то либо скобки либо операции
			//если операция то проверяем пуст ли стек, если стек пуст кладем операцию в стек, если в стеке есть операция,
			// сравниваем их, если операция в стеке равносильная или сильнее, то выносим ее в контейнер, а новую операцию кладем в стек
			if (inf_cont[i].type == operation) {
				
				// случаи для сравнения 
				
				/* 
				// 1 если у нас + или - мы всегда переносим в цикле операции стека
				// все кроме ( значит цикл while пока стек не пуст или не (
				if (inf_cont[i].Str == "+" || inf_cont[i].Str == "-") {
					while (!(operation_stack.IsEmpty()) && operation_stack.top().Str != "(") {
						post_cont.push_back(operation_stack.pop());
					}
				}
				// 2 если у нас * или / мы переносим в цикле операции стека 
				// пока не встретим ( или + или -
				if (inf_cont[i].Str == "*" || inf_cont[i].Str == "/") {
					while (!(operation_stack.IsEmpty()) && (operation_stack.top().Str == "*" || operation_stack.top().Str == "/" )) {
						post_cont.push_back(operation_stack.pop());
					}
				}
				*/
				while (inf_cont[i].Prioryty <= operation_stack.top().Prioryty) {
					post_cont.push_back(operation_stack.pop());
				}
				operation_stack.push(inf_cont[i]);
			}
			//если ( то кладем ее в стек
			if (inf_cont[i].type == opBr) {
				operation_stack.push(inf_cont[i]);
			}
			//если ) то переносим в контейнер все операции до ( а саму ( удаляем из стека
			if (inf_cont[i].type == clBr) {
				while (!operation_stack.IsEmpty() && operation_stack.top().Str != "(") {
					post_cont.push_back(operation_stack.pop());
				}
				if (!operation_stack.IsEmpty() && operation_stack.top().Str == "(") {
					operation_stack.pop();
				}
				else{
					throw "ERR неверный ввод операций, есть закрытая скобка, но нет открытой";
				}
			}
		}
		//когда прошлись по всем операциям, пока стек не пуст переносим все операции в контейнер
		while (!operation_stack.IsEmpty()) {
			Token op = operation_stack.pop();
			if (op.type == opBr) {
				throw "ERR неверный ввод операций, есть открытая скобка, но нет закрытой";
			}
			if (op.type == operation && op.Str!="") {
				post_cont.push_back(op);
			}
		}
	}

	//вычислить значение постфиксного контейнера
	double Calculate_postfix() {
		TDynamicStack<double> num;
		for (int i = 0; i < post_cont.getsize(); i++) {
			if (post_cont[i].type == number) {
				num.push(post_cont[i].Val);
			}
			if (post_cont[i].type == operation) {
				
				double second_operand = num.pop(),res;
				double first_operand = num.pop();
				if (post_cont[i].Str == "+") {
					res = (first_operand + second_operand);
				}
				if (post_cont[i].Str == "-") {
					res = (first_operand - second_operand);
				}
				if (post_cont[i].Str == "*") {
					res =(first_operand * second_operand);
				}
				if (post_cont[i].Str == "/") {
					res = (first_operand / second_operand);
				}
				num.push(res);
			}
		}
		double final = num.pop();
		if (num.IsEmpty()) {
			return final;
		}
		else { throw "Недотсаточно операций в стеке"; }
	}

	///вычислить значение
	//отличается от  предыдущего метода тем, что в нем выполняется автоматический перевод строки в контейнеры
	double Calculate() {
		inf_cont.clear();
		post_cont.clear();
		this->infix_to_cont();
		this->infix_cont_to_postfix_cont();
		TDynamicStack<double> num;
		for (int i = 0; i < post_cont.getsize(); i++) {
			if (post_cont[i].type == number) {
				num.push(post_cont[i].Val);
			}
			if (post_cont[i].type == operation) {

				double second_operand = num.pop(), res;
				double first_operand = num.pop();
				if (post_cont[i].Str == "+") {
					res = (first_operand + second_operand);
				}
				if (post_cont[i].Str == "-") {
					res = (first_operand - second_operand);
				}
				if (post_cont[i].Str == "*") {
					res = (first_operand * second_operand);
				}
				if (post_cont[i].Str == "/") {
					res = (first_operand / second_operand);
				}
				num.push(res);
			}
		}
		double final = num.pop();
		if (num.IsEmpty()) {
			return final;
		}
		else { throw "Недотсаточно операций в стеке"; }
	}

	double Calc(std::function<double(const std::string&)>get_var = NULL) {
		TDynamicStack<double> num_st;
		TDynamicStack<Token> oper_st;
		std::map <std::string,double> variable_cache;
		for (int i = 0; i < inf_cont.getsize(); i++) {
			if (inf_cont[i].type == opBr) {
				oper_st.push(inf_cont[i]);
			}
			if (inf_cont[i].type == Sin) {
				oper_st.push(inf_cont[i]);
			}

			if (inf_cont[i].type == Cos) {
				oper_st.push(inf_cont[i]);
			}

			if (inf_cont[i].type == e) {
				oper_st.push(inf_cont[i]);
			}

			if (inf_cont[i].type == Ln) {
				oper_st.push(inf_cont[i]);
			}

			if (inf_cont[i].type == operation && inf_cont[i].Str!="^") {
				while (oper_st.top().Prioryty >= inf_cont[i].Prioryty) {
					double op2 = num_st.pop(), op1 = num_st.pop(), tmp;
					std::string operation = oper_st.pop().Str;
					if (operation == "+") {
						tmp = op1 + op2;
					}
					if (operation == "-") {
						tmp = op1 - op2;
					}
					if (operation == "*") {
						tmp = op1 * op2;
					}
					if (operation == "/") {
						tmp = op1 / op2;
					}
					if (operation == "^") {
						tmp = pow(op1, op2);
					}
					num_st.push(tmp);
				}
				oper_st.push(inf_cont[i]);
			}
			if (inf_cont[i].Str == "^") {
				while (oper_st.top().Prioryty > inf_cont[i].Prioryty) {
					double op2 = num_st.pop(), op1 = num_st.pop(), tmp;
					std::string operation = oper_st.pop().Str;
					tmp = pow(op1, op2);
					num_st.push(tmp);
				}
				oper_st.push(inf_cont[i]);
			}
		
			if (inf_cont[i].type == clBr) {
				while (oper_st.top().type != opBr && oper_st.top().type != Sin &&
					oper_st.top().type != Cos && oper_st.top().type != Ln &&
					oper_st.top().type != e) {
					double op2 = num_st.pop(), op1 = num_st.pop(), res_op;
					std::string operation = oper_st.pop().Str;
					if (operation == "+") res_op = op1 + op2;
					else if (operation == "-") res_op = op1 - op2;
					else if (operation == "*") res_op = op1 * op2;
					else if (operation == "/") {
						if (op2 == 0) throw "деление на ноль";
						res_op = op1 / op2;
					}
					else if (operation == "^") res_op = pow(op1,op2);

					num_st.push(res_op);
				}
				if (oper_st.top().type == Sin) {
					num_st.push(sin(num_st.pop()));
				}
				else if (oper_st.top().type == Cos) {
					num_st.push(cos(num_st.pop()));
				}
				else if (oper_st.top().type == Ln) {
					if (num_st.top() <= 0) throw "аргумент логарифма должен быть > 0";
					num_st.push(log(num_st.pop()));
				}
				else if (oper_st.top().type == e) {
					num_st.push(exp(num_st.pop()));
				}

				oper_st.pop();
			}

			if (inf_cont[i].type == number) {
				num_st.push(inf_cont[i].Val);
			}
			if (inf_cont[i].type == variable) {
				std::string& var_name = inf_cont[i].Str;
				auto it = variable_cache.find(var_name);
				if (it == variable_cache.end()) {
					double Val = get_var(inf_cont[i].Str);
					it = variable_cache.emplace(var_name, Val).first;
				}
				num_st.push(it->second);
			}
		}
		if (oper_st.IsEmpty() && !num_st.IsEmpty()) {
			double res = num_st.pop();
			if (num_st.IsEmpty()) {
				return res;
			}
			throw "не хватает операций"; 
		}
		throw "не хватает чисел или скобок"; 
	}

};

