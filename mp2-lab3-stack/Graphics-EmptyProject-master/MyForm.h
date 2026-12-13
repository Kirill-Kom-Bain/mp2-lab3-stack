#pragma once

#include "../Calculator.h"

#include "../Cont.h"

#include "../stack.h"

#include "../Token.h"

#include<string>

#include <msclr/marshal_cppstd.h>
//фиктивная ф-ция для передачи в метод Calc который ожидает в параметрах вызова ф-цию
struct get_var {
	double value;
	explicit get_var(double v) : value(v) {}
	double operator()(const std::string&) const {
		return value;
	}
};
//проверка одна ли и та же буква используется
bool var_same(const std::vector<std::string>& vars) {
	if (vars.empty()) return false;
	for (size_t i = 1; i < vars.size(); i++) {
		if (vars[i] != vars[0]) {
			return false;
		}
	}
	return true;
}

namespace CppWinForm1 {

	using namespace System;

	using namespace System::ComponentModel;

	using namespace System::Collections;

	using namespace System::Windows::Forms;

	using namespace System::Data;

	using namespace System::Drawing;

														//объявление класса формы
	public ref class MyForm : public System::Windows::Forms::Form

	{

	public:
														//конструктор окна
		MyForm(void)

		{

			InitializeComponent();

			gr = CreateGraphics();

		}



	protected:
														//дестрктор окна
		~MyForm()

		{

			if (components)

			{

				delete components;

			}

		}


														//объявление полей классов 
														// (сюда кладутся ссылки на созданные эл-ты )
	private: System::Windows::Forms::TextBox^ textBox1;

	private: System::Windows::Forms::Button^ Ok;

	private: System::Windows::Forms::ColorDialog^ colorDialog1;

	private: System::Windows::Forms::Label^ label1;

	private: System::Drawing::Graphics^ gr;



	private:
		//служебный контейнер для невизуальных компонентов, 
		//которые дизайнер форм складывает туда, чтобы централизованно их удалить

		System::ComponentModel::Container^ components;

		// Инициализация элементов формы 
		// генерируется дизайнером форм
		// руками не править, менять через визуальный редактор
#pragma region Windows Form Designer generated code

		void InitializeComponent(void)

		{
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->Ok = (gcnew System::Windows::Forms::Button());
			this->colorDialog1 = (gcnew System::Windows::Forms::ColorDialog());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(12, 27);
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(260, 26);
			this->textBox1->TabIndex = 0;
			// 
			// Ok
			// 
			this->Ok->Location = System::Drawing::Point(278, 27);
			this->Ok->Name = L"Ok";
			this->Ok->Size = System::Drawing::Size(70, 26);
			this->Ok->TabIndex = 1;
			this->Ok->TabStop = false;
			this->Ok->Text = L"=";
			this->Ok->UseVisualStyleBackColor = true;
			this->Ok->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(354, 33);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(51, 20);
			this->label1->TabIndex = 2;
			this->label1->Text = L"label1";
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1550, 3000);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->Ok);
			this->Controls->Add(this->textBox1);
			this->Name = L"MyForm";
			this->Text = L"Калькулятор";
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}

#pragma endregion

	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {

		std::string infix = msclr::interop::marshal_as<std::string>(textBox1->Text);

		Calculator el(infix);

		el.infix_to_cont();

		Graphics^ gr = this->CreateGraphics();

		//очистить графику
		gr->Clear(this->BackColor);

		//подсчет количества переменных в строке
		std::vector<std::string> vars;
		for (int i = 0; i < el.inf_cont.getsize(); i++) {
			if (el.inf_cont[i].type == variable) {
				vars.push_back(el.inf_cont[i].Str);
			}
		}

		int variable_counter = static_cast<int>(vars.size());

		//не встретили переменных
		if (variable_counter == 0) {
			double res = el.Calc();
			label1->Text = res.ToString();
		}

		//встретилась одна переменная
		if (var_same(vars)) {
			label1->Text = "Смотри график";

			
			//рамка
			//0x
			gr->DrawLine(Pens::Gray, 20, 80, 1019, 80);
			gr->DrawLine(Pens::Gray, 20, 681, 1019, 681);
			//0y
			gr->DrawLine(Pens::Gray, 18, 80, 18, 681);
			gr->DrawLine(Pens::Gray, 1019, 80, 1019, 681);
			//ось ох
			gr->DrawLine(Pens::Black, 20, 381, 1019, 381);
			//ось оу
			gr->DrawLine(Pens::Black, 519, 80, 519, 681);

			int cx = 519;      // центр по x
			int cy = 381;      // центр по y
			int scale = 25;    // пикселей на 1 риску
			int tick = 5;      // половина риски
			int arrow = 8;     // отклонение стрелочки
			double step = 0.02; // шаг рисовки графика

			for (int x = -19; x <= 19; x++) {
				int px = cx + x * scale;
				gr->DrawLine(Pens::LightGray, px, 80, px, 681);
			}
			for (int y = -11; y <= 11; y++) {
				int py = cy - y * scale;
				gr->DrawLine(Pens::LightGray, 20, py, 1019, py);
			}
			// риски по оси Ох
			for (int x = -19; x <= 19; x++) {
				if (x == 0) continue;
				int px = cx + x * scale;
				gr->DrawLine(Pens::Black, px, cy - tick, px, cy + tick);
			}
			//риски по оси Оу 
			for (int y = -11; y <= 11; y++) {
				if (y == 0) continue;
				int py = cy - y * scale;
				gr->DrawLine(Pens::Black, cx - tick, py, cx + tick, py);
			}
			// Стрелочка на оx
			gr->DrawLine(Pens::Black, 1019 - arrow, cy - arrow, 1019, cy);
			gr->DrawLine(Pens::Black, 1019 - arrow, cy + arrow, 1019, cy);
			// Стрелочка на оy
			gr->DrawLine(Pens::Black, cx - arrow, 80 + arrow, cx, 80);
			gr->DrawLine(Pens::Black, cx + arrow, 80 + arrow, cx, 80);
			//задаем границы для отрисованного графика
			gr->SetClip(System::Drawing::Rectangle(20, 80, 1019 - 20, 681 - 80));
			//рисуем график
			for (double x = -20.0; x < 20.0; x += step) {
				double next_x = x + step;
				if (next_x > 20.0) next_x = 20.0;

				try {
					double y_start = el.Calc(get_var(x));
					double y_end = el.Calc(get_var(next_x));

					if (System::Double::IsNaN(y_start) || System::Double::IsInfinity(y_start) ||
						System::Double::IsNaN(y_end) || System::Double::IsInfinity(y_end)) {
						continue;
					}

					int x1 = static_cast<int>(System::Math::Round(cx + x * scale));
					int y1 = static_cast<int>(System::Math::Round(cy - y_start * scale));
					int x2 = static_cast<int>(System::Math::Round(cx + next_x * scale));
					int y2 = static_cast<int>(System::Math::Round(cy - y_end * scale));
					if (System::Math::Abs(y_start) < 100.0 && System::Math::Abs(y_end) < 100.0){
						gr->DrawLine(Pens::Blue, x1, y1, x2, y2);
					}
				}
				//ловим деление на 0 запрещенные диапазоны ф-ций типа ln(-1), ln(-5)
				catch (...) {
					continue;
				}
			}
			//обрезаем все что за перделами границы
			gr->ResetClip();
		}
		//встретилось больше одной переменной
		else{

			label1->Text = "Калькулятор поддерживает не более одной переменной"; 
		}
	}


private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void pictureBox1_Click(System::Object^ sender, System::EventArgs^ e) {
}
};

}