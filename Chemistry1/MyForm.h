#pragma once
#include <fstream>
#include <string>
#include <vector>
#include "json.hpp"
#include <msclr/marshal_cppstd.h>

namespace Chemistry1 {
   
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Сводка для MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	private:
		static ref struct Reactions {
			String^ reactant1;
			String^ reactant2;
			String^ product;
			String^ reaction_info;
			String^ product_info;
		};
		static System::Collections::Generic::List<Reactions^>^ allReactions = gcnew System::Collections::Generic::List<Reactions^>();
		static array<String^>^ element;
		static array<String^>^ oxides;
		static array<String^>^ bases;
		static array<String^>^ acids;
		static array<String^>^ salts;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label3;
	public:
		MyForm(void)
		{
			InitializeComponent();
			String^ exeDir = System::IO::Path::GetDirectoryName(System::Reflection::Assembly::GetExecutingAssembly()->Location);
			String^ reagentsPath = System::IO::Path::Combine(exeDir, "reagents.json");
			String^ reactionsPath = System::IO::Path::Combine(exeDir, "reactions.json");
			LoadReagentsFromJson(reagentsPath);
			LoadReactionsFromJson(reactionsPath);
		}
		static void LoadReactionsFromJson(String^ jsonPath) {
			std::string path = msclr::interop::marshal_as<std::string>(jsonPath);
			std::ifstream file(path);

			if (!file.is_open()) return;

			nlohmann::json j;
			file >> j;

			allReactions->Clear();

			for (auto& item : j["reactions"]) {
				Reactions^ r = gcnew Reactions();
				r->reactant1 = StdToClr(item["reactant1"].get<std::string>());
				r->reactant2 = StdToClr(item["reactant2"].get<std::string>());
				r->product = StdToClr(item["product"].get<std::string>());
				r->reaction_info = StdToClr(item["reaction_info"].get<std::string>());
				r->product_info = StdToClr(item["product_info"].get<std::string>());

				allReactions->Add(r);
			}
		}

	public:
		static String^ StdToClr(const std::string& s) {
			return gcnew String(s.c_str(), 0, (int)s.size(), System::Text::Encoding::UTF8);
		}

		static void LoadReagentsFromJson(String^ jsonPath) {
			std::string path = msclr::interop::marshal_as<std::string>(jsonPath);

			std::ifstream file(path);
			if (!file.is_open()) {
				MessageBox::Show("Не удалось открыть файл reagents.json:\n" + jsonPath,
					"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
				return;
			}

			nlohmann::json j;
			file >> j;

			std::vector<std::string> vElement, vOxides, vBases, vAcids, vSalts;

			for (auto& item : j["reagents"]) {
				std::string name = item["name"].get<std::string>();
				std::string group = item["group"].get<std::string>();

				if (group == "\xd0\x9f\xd1\x80\xd0\xbe\xd1\x81\xd1\x82\xd1\x8b\xd0\xb5 \xd0\xb2\xd0\xb5\xd1\x89\xd0\xb5\xd1\x81\xd1\x82\xd0\xb2\xd0\xb0") 
					vElement.push_back(name);
				else if (group == "\xd0\x9e\xd0\xba\xd1\x81\xd0\xb8\xd0\xb4\xd1\x8b")        
					vOxides.push_back(name);
				else if (group == "\xd0\x9e\xd1\x81\xd0\xbd\xd0\xbe\xd0\xb2\xd0\xb0\xd0\xbd\xd0\xb8\xd1\x8f") 
					vBases.push_back(name);
				else if (group == "\xd0\x9a\xd0\xb8\xd1\x81\xd0\xbb\xd0\xbe\xd1\x82\xd1\x8b") 
					vAcids.push_back(name);
				else if (group == "\xd0\xa1\xd0\xbe\xd0\xbb\xd0\xb8")                          
					vSalts.push_back(name);
			}

			element = gcnew array<String^>((int)vElement.size());
			for (int i = 0; i < (int)vElement.size(); i++) element[i] = StdToClr(vElement[i]);

			oxides = gcnew array<String^>((int)vOxides.size());
			for (int i = 0; i < (int)vOxides.size(); i++) oxides[i] = StdToClr(vOxides[i]);

			bases = gcnew array<String^>((int)vBases.size());
			for (int i = 0; i < (int)vBases.size(); i++) bases[i] = StdToClr(vBases[i]);

			acids = gcnew array<String^>((int)vAcids.size());
			for (int i = 0; i < (int)vAcids.size(); i++) acids[i] = StdToClr(vAcids[i]);

			salts = gcnew array<String^>((int)vSalts.size());
			for (int i = 0; i < (int)vSalts.size(); i++) salts[i] = StdToClr(vSalts[i]);
		}
	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ button_close;
	protected:

	private: System::Windows::Forms::Button^ button_collapse_into_window;
	private: System::Windows::Forms::Button^ button_collapse;
	private: System::Windows::Forms::GroupBox^ groupBox1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::ComboBox^ comboBox_B;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::ComboBox^ comboBox_A;
	private: System::Windows::Forms::GroupBox^ groupBox2;
	private: System::Windows::Forms::GroupBox^ groupBox3;
	private: System::Windows::Forms::RadioButton^ radioButton_elements1;
	private: System::Windows::Forms::RadioButton^ radioButton_oxides1;
	private: System::Windows::Forms::RadioButton^ radioButton_bases1;
	private: System::Windows::Forms::RadioButton^ radioButton_acids1;
	private: System::Windows::Forms::RadioButton^ radioButton_salts1;
	private: System::Windows::Forms::Button^ button_clear;
	private:
		int myWidth = 600;
		int myHeigth = 600;
	private: System::Windows::Forms::Button^ button_react;
	private: System::Windows::Forms::TextBox^ textBox_result;
	private: System::Windows::Forms::TextBox^ textBox_result_information;
	private: System::Windows::Forms::TextBox^ textBox_reaction_information;
	private: System::Windows::Forms::GroupBox^ groupBox4;
	private: System::Windows::Forms::RadioButton^ radioButton_elements2;
	private: System::Windows::Forms::RadioButton^ radioButton_oxides2;
	private: System::Windows::Forms::RadioButton^ radioButton_bases2;
	private: System::Windows::Forms::RadioButton^ radioButton_acids2;
	private: System::Windows::Forms::RadioButton^ radioButton_salts2;

	protected:

	private:
		/// <summary>
		/// Обязательная переменная конструктора.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Требуемый метод для поддержки конструктора — не изменяйте 
		/// содержимое этого метода с помощью редактора кода.
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MyForm::typeid));
			this->button_close = (gcnew System::Windows::Forms::Button());
			this->button_collapse_into_window = (gcnew System::Windows::Forms::Button());
			this->button_collapse = (gcnew System::Windows::Forms::Button());
			this->groupBox1 = (gcnew System::Windows::Forms::GroupBox());
			this->groupBox4 = (gcnew System::Windows::Forms::GroupBox());
			this->radioButton_elements2 = (gcnew System::Windows::Forms::RadioButton());
			this->radioButton_oxides2 = (gcnew System::Windows::Forms::RadioButton());
			this->radioButton_bases2 = (gcnew System::Windows::Forms::RadioButton());
			this->radioButton_acids2 = (gcnew System::Windows::Forms::RadioButton());
			this->radioButton_salts2 = (gcnew System::Windows::Forms::RadioButton());
			this->groupBox3 = (gcnew System::Windows::Forms::GroupBox());
			this->radioButton_elements1 = (gcnew System::Windows::Forms::RadioButton());
			this->radioButton_oxides1 = (gcnew System::Windows::Forms::RadioButton());
			this->radioButton_bases1 = (gcnew System::Windows::Forms::RadioButton());
			this->radioButton_acids1 = (gcnew System::Windows::Forms::RadioButton());
			this->radioButton_salts1 = (gcnew System::Windows::Forms::RadioButton());
			this->button_clear = (gcnew System::Windows::Forms::Button());
			this->button_react = (gcnew System::Windows::Forms::Button());
			this->textBox_result = (gcnew System::Windows::Forms::TextBox());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->comboBox_B = (gcnew System::Windows::Forms::ComboBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->comboBox_A = (gcnew System::Windows::Forms::ComboBox());
			this->groupBox2 = (gcnew System::Windows::Forms::GroupBox());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->textBox_result_information = (gcnew System::Windows::Forms::TextBox());
			this->textBox_reaction_information = (gcnew System::Windows::Forms::TextBox());
			this->groupBox1->SuspendLayout();
			this->groupBox4->SuspendLayout();
			this->groupBox3->SuspendLayout();
			this->groupBox2->SuspendLayout();
			this->SuspendLayout();
			// 
			// button_close
			// 
			this->button_close->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->button_close->BackColor = System::Drawing::Color::Transparent;
			this->button_close->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->button_close->ForeColor = System::Drawing::Color::White;
			this->button_close->Location = System::Drawing::Point(1433, 12);
			this->button_close->Name = L"button_close";
			this->button_close->Size = System::Drawing::Size(70, 39);
			this->button_close->TabIndex = 0;
			this->button_close->Text = L"X";
			this->button_close->UseVisualStyleBackColor = false;
			this->button_close->Click += gcnew System::EventHandler(this, &MyForm::button_close_Click);
			this->button_close->MouseEnter += gcnew System::EventHandler(this, &MyForm::button_close_MouseEnter);
			this->button_close->MouseLeave += gcnew System::EventHandler(this, &MyForm::button_close_MouseLeave);
			// 
			// button_collapse_into_window
			// 
			this->button_collapse_into_window->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->button_collapse_into_window->BackColor = System::Drawing::Color::Transparent;
			this->button_collapse_into_window->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->button_collapse_into_window->ForeColor = System::Drawing::Color::White;
			this->button_collapse_into_window->Location = System::Drawing::Point(1357, 12);
			this->button_collapse_into_window->Name = L"button_collapse_into_window";
			this->button_collapse_into_window->Size = System::Drawing::Size(70, 39);
			this->button_collapse_into_window->TabIndex = 1;
			this->button_collapse_into_window->Text = L"❐";
			this->button_collapse_into_window->UseVisualStyleBackColor = false;
			this->button_collapse_into_window->Click += gcnew System::EventHandler(this, &MyForm::button_collapse_into_window_Click);
			this->button_collapse_into_window->MouseEnter += gcnew System::EventHandler(this, &MyForm::button_collapse_into_window_MouseEnter);
			this->button_collapse_into_window->MouseLeave += gcnew System::EventHandler(this, &MyForm::button_collapse_into_window_MouseLeave);
			// 
			// button_collapse
			// 
			this->button_collapse->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->button_collapse->BackColor = System::Drawing::Color::Transparent;
			this->button_collapse->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->button_collapse->ForeColor = System::Drawing::Color::White;
			this->button_collapse->Location = System::Drawing::Point(1281, 12);
			this->button_collapse->Name = L"button_collapse";
			this->button_collapse->Size = System::Drawing::Size(70, 39);
			this->button_collapse->TabIndex = 2;
			this->button_collapse->Text = L"—";
			this->button_collapse->UseVisualStyleBackColor = false;
			this->button_collapse->Click += gcnew System::EventHandler(this, &MyForm::button_collapse_Click);
			this->button_collapse->MouseEnter += gcnew System::EventHandler(this, &MyForm::button_collapse_MouseEnter);
			this->button_collapse->MouseLeave += gcnew System::EventHandler(this, &MyForm::button_collapse_MouseLeave);
			// 
			// groupBox1
			// 
			this->groupBox1->BackColor = System::Drawing::Color::Transparent;
			this->groupBox1->Controls->Add(this->groupBox4);
			this->groupBox1->Controls->Add(this->groupBox3);
			this->groupBox1->Controls->Add(this->button_clear);
			this->groupBox1->Controls->Add(this->button_react);
			this->groupBox1->Controls->Add(this->textBox_result);
			this->groupBox1->Controls->Add(this->label2);
			this->groupBox1->Controls->Add(this->comboBox_B);
			this->groupBox1->Controls->Add(this->label1);
			this->groupBox1->Controls->Add(this->comboBox_A);
			this->groupBox1->ForeColor = System::Drawing::Color::White;
			this->groupBox1->Location = System::Drawing::Point(12, 57);
			this->groupBox1->Name = L"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(1491, 384);
			this->groupBox1->TabIndex = 3;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = L"Реакция";
			// 
			// groupBox4
			// 
			this->groupBox4->Controls->Add(this->radioButton_elements2);
			this->groupBox4->Controls->Add(this->radioButton_oxides2);
			this->groupBox4->Controls->Add(this->radioButton_bases2);
			this->groupBox4->Controls->Add(this->radioButton_acids2);
			this->groupBox4->Controls->Add(this->radioButton_salts2);
			this->groupBox4->ForeColor = System::Drawing::Color::White;
			this->groupBox4->Location = System::Drawing::Point(459, 76);
			this->groupBox4->Name = L"groupBox4";
			this->groupBox4->Size = System::Drawing::Size(167, 228);
			this->groupBox4->TabIndex = 18;
			this->groupBox4->TabStop = false;
			this->groupBox4->Text = L"Вещества";
			// 
			// radioButton_elements2
			// 
			this->radioButton_elements2->AutoSize = true;
			this->radioButton_elements2->Location = System::Drawing::Point(6, 33);
			this->radioButton_elements2->Name = L"radioButton_elements2";
			this->radioButton_elements2->Size = System::Drawing::Size(154, 33);
			this->radioButton_elements2->TabIndex = 7;
			this->radioButton_elements2->TabStop = true;
			this->radioButton_elements2->Text = L"Элементы";
			this->radioButton_elements2->UseVisualStyleBackColor = true;
			this->radioButton_elements2->CheckedChanged += gcnew System::EventHandler(this, &MyForm::radioButtons2_CheckedChanged);
			// 
			// radioButton_oxides2
			// 
			this->radioButton_oxides2->AutoSize = true;
			this->radioButton_oxides2->Location = System::Drawing::Point(6, 72);
			this->radioButton_oxides2->Name = L"radioButton_oxides2";
			this->radioButton_oxides2->Size = System::Drawing::Size(121, 33);
			this->radioButton_oxides2->TabIndex = 8;
			this->radioButton_oxides2->TabStop = true;
			this->radioButton_oxides2->Text = L"Оксиды";
			this->radioButton_oxides2->UseVisualStyleBackColor = true;
			this->radioButton_oxides2->CheckedChanged += gcnew System::EventHandler(this, &MyForm::radioButtons2_CheckedChanged);
			// 
			// radioButton_bases2
			// 
			this->radioButton_bases2->AutoSize = true;
			this->radioButton_bases2->Location = System::Drawing::Point(6, 111);
			this->radioButton_bases2->Name = L"radioButton_bases2";
			this->radioButton_bases2->Size = System::Drawing::Size(158, 33);
			this->radioButton_bases2->TabIndex = 9;
			this->radioButton_bases2->TabStop = true;
			this->radioButton_bases2->Text = L"Основания";
			this->radioButton_bases2->UseVisualStyleBackColor = true;
			this->radioButton_bases2->CheckedChanged += gcnew System::EventHandler(this, &MyForm::radioButtons2_CheckedChanged);
			// 
			// radioButton_acids2
			// 
			this->radioButton_acids2->AutoSize = true;
			this->radioButton_acids2->Location = System::Drawing::Point(6, 150);
			this->radioButton_acids2->Name = L"radioButton_acids2";
			this->radioButton_acids2->Size = System::Drawing::Size(131, 33);
			this->radioButton_acids2->TabIndex = 10;
			this->radioButton_acids2->TabStop = true;
			this->radioButton_acids2->Text = L"Кислоты";
			this->radioButton_acids2->UseVisualStyleBackColor = true;
			this->radioButton_acids2->CheckedChanged += gcnew System::EventHandler(this, &MyForm::radioButtons2_CheckedChanged);
			// 
			// radioButton_salts2
			// 
			this->radioButton_salts2->AutoSize = true;
			this->radioButton_salts2->Location = System::Drawing::Point(6, 189);
			this->radioButton_salts2->Name = L"radioButton_salts2";
			this->radioButton_salts2->Size = System::Drawing::Size(92, 33);
			this->radioButton_salts2->TabIndex = 11;
			this->radioButton_salts2->TabStop = true;
			this->radioButton_salts2->Text = L"Соли";
			this->radioButton_salts2->UseVisualStyleBackColor = true;
			this->radioButton_salts2->CheckedChanged += gcnew System::EventHandler(this, &MyForm::radioButtons2_CheckedChanged);
			// 
			// groupBox3
			// 
			this->groupBox3->Controls->Add(this->radioButton_elements1);
			this->groupBox3->Controls->Add(this->radioButton_oxides1);
			this->groupBox3->Controls->Add(this->radioButton_bases1);
			this->groupBox3->Controls->Add(this->radioButton_acids1);
			this->groupBox3->Controls->Add(this->radioButton_salts1);
			this->groupBox3->ForeColor = System::Drawing::Color::White;
			this->groupBox3->Location = System::Drawing::Point(6, 76);
			this->groupBox3->Name = L"groupBox3";
			this->groupBox3->Size = System::Drawing::Size(167, 228);
			this->groupBox3->TabIndex = 17;
			this->groupBox3->TabStop = false;
			this->groupBox3->Text = L"Вещества";
			// 
			// radioButton_elements1
			// 
			this->radioButton_elements1->AutoSize = true;
			this->radioButton_elements1->Location = System::Drawing::Point(6, 33);
			this->radioButton_elements1->Name = L"radioButton_elements1";
			this->radioButton_elements1->Size = System::Drawing::Size(154, 33);
			this->radioButton_elements1->TabIndex = 7;
			this->radioButton_elements1->TabStop = true;
			this->radioButton_elements1->Text = L"Элементы";
			this->radioButton_elements1->UseVisualStyleBackColor = true;
			this->radioButton_elements1->CheckedChanged += gcnew System::EventHandler(this, &MyForm::radioButtons1_CheckedChanged);
			// 
			// radioButton_oxides1
			// 
			this->radioButton_oxides1->AutoSize = true;
			this->radioButton_oxides1->Location = System::Drawing::Point(6, 72);
			this->radioButton_oxides1->Name = L"radioButton_oxides1";
			this->radioButton_oxides1->Size = System::Drawing::Size(121, 33);
			this->radioButton_oxides1->TabIndex = 8;
			this->radioButton_oxides1->TabStop = true;
			this->radioButton_oxides1->Text = L"Оксиды";
			this->radioButton_oxides1->UseVisualStyleBackColor = true;
			this->radioButton_oxides1->CheckedChanged += gcnew System::EventHandler(this, &MyForm::radioButtons1_CheckedChanged);
			// 
			// radioButton_bases1
			// 
			this->radioButton_bases1->AutoSize = true;
			this->radioButton_bases1->Location = System::Drawing::Point(6, 111);
			this->radioButton_bases1->Name = L"radioButton_bases1";
			this->radioButton_bases1->Size = System::Drawing::Size(158, 33);
			this->radioButton_bases1->TabIndex = 9;
			this->radioButton_bases1->TabStop = true;
			this->radioButton_bases1->Text = L"Основания";
			this->radioButton_bases1->UseVisualStyleBackColor = true;
			this->radioButton_bases1->CheckedChanged += gcnew System::EventHandler(this, &MyForm::radioButtons1_CheckedChanged);
			// 
			// radioButton_acids1
			// 
			this->radioButton_acids1->AutoSize = true;
			this->radioButton_acids1->Location = System::Drawing::Point(6, 150);
			this->radioButton_acids1->Name = L"radioButton_acids1";
			this->radioButton_acids1->Size = System::Drawing::Size(131, 33);
			this->radioButton_acids1->TabIndex = 10;
			this->radioButton_acids1->TabStop = true;
			this->radioButton_acids1->Text = L"Кислоты";
			this->radioButton_acids1->UseVisualStyleBackColor = true;
			this->radioButton_acids1->CheckedChanged += gcnew System::EventHandler(this, &MyForm::radioButtons1_CheckedChanged);
			// 
			// radioButton_salts1
			// 
			this->radioButton_salts1->AutoSize = true;
			this->radioButton_salts1->Location = System::Drawing::Point(6, 189);
			this->radioButton_salts1->Name = L"radioButton_salts1";
			this->radioButton_salts1->Size = System::Drawing::Size(92, 33);
			this->radioButton_salts1->TabIndex = 11;
			this->radioButton_salts1->TabStop = true;
			this->radioButton_salts1->Text = L"Соли";
			this->radioButton_salts1->UseVisualStyleBackColor = true;
			this->radioButton_salts1->CheckedChanged += gcnew System::EventHandler(this, &MyForm::radioButtons1_CheckedChanged);
			// 
			// button_clear
			// 
			this->button_clear->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->button_clear->ForeColor = System::Drawing::Color::White;
			this->button_clear->Location = System::Drawing::Point(170, 331);
			this->button_clear->Name = L"button_clear";
			this->button_clear->Size = System::Drawing::Size(160, 36);
			this->button_clear->TabIndex = 6;
			this->button_clear->Text = L"Очистить";
			this->button_clear->UseVisualStyleBackColor = true;
			this->button_clear->Click += gcnew System::EventHandler(this, &MyForm::button_clear_Click);
			// 
			// button_react
			// 
			this->button_react->BackColor = System::Drawing::Color::Transparent;
			this->button_react->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->button_react->ForeColor = System::Drawing::Color::White;
			this->button_react->Location = System::Drawing::Point(6, 331);
			this->button_react->Name = L"button_react";
			this->button_react->Size = System::Drawing::Size(155, 36);
			this->button_react->TabIndex = 5;
			this->button_react->Text = L"Выполнить";
			this->button_react->UseVisualStyleBackColor = false;
			this->button_react->Click += gcnew System::EventHandler(this, &MyForm::button_react_Click);
			// 
			// textBox_result
			// 
			this->textBox_result->Location = System::Drawing::Point(912, 33);
			this->textBox_result->Multiline = true;
			this->textBox_result->Name = L"textBox_result";
			this->textBox_result->ReadOnly = true;
			this->textBox_result->Size = System::Drawing::Size(573, 37);
			this->textBox_result->TabIndex = 4;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(879, 36);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(27, 29);
			this->label2->TabIndex = 3;
			this->label2->Text = L"=";
			// 
			// comboBox_B
			// 
			this->comboBox_B->FormattingEnabled = true;
			this->comboBox_B->Location = System::Drawing::Point(459, 33);
			this->comboBox_B->Name = L"comboBox_B";
			this->comboBox_B->Size = System::Drawing::Size(414, 37);
			this->comboBox_B->TabIndex = 2;
			this->comboBox_B->TextChanged += gcnew System::EventHandler(this, &MyForm::comboBoxes_TextChanged);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(426, 36);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(27, 29);
			this->label1->TabIndex = 1;
			this->label1->Text = L"+";
			// 
			// comboBox_A
			// 
			this->comboBox_A->FormattingEnabled = true;
			this->comboBox_A->Location = System::Drawing::Point(6, 33);
			this->comboBox_A->Name = L"comboBox_A";
			this->comboBox_A->Size = System::Drawing::Size(414, 37);
			this->comboBox_A->TabIndex = 0;
			this->comboBox_A->TextChanged += gcnew System::EventHandler(this, &MyForm::comboBoxes_TextChanged);
			// 
			// groupBox2
			// 
			this->groupBox2->BackColor = System::Drawing::Color::Transparent;
			this->groupBox2->Controls->Add(this->label4);
			this->groupBox2->Controls->Add(this->label3);
			this->groupBox2->Controls->Add(this->textBox_result_information);
			this->groupBox2->Controls->Add(this->textBox_reaction_information);
			this->groupBox2->ForeColor = System::Drawing::Color::White;
			this->groupBox2->Location = System::Drawing::Point(12, 447);
			this->groupBox2->Name = L"groupBox2";
			this->groupBox2->Size = System::Drawing::Size(1491, 451);
			this->groupBox2->TabIndex = 4;
			this->groupBox2->TabStop = false;
			this->groupBox2->Text = L"Результаты";
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(618, 242);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(357, 29);
			this->label4->TabIndex = 8;
			this->label4->Text = L"Описание результата реакции";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(681, 30);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(225, 29);
			this->label3->TabIndex = 7;
			this->label3->Text = L"Описание реакции";
			// 
			// textBox_result_information
			// 
			this->textBox_result_information->Location = System::Drawing::Point(6, 277);
			this->textBox_result_information->Multiline = true;
			this->textBox_result_information->Name = L"textBox_result_information";
			this->textBox_result_information->ReadOnly = true;
			this->textBox_result_information->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->textBox_result_information->Size = System::Drawing::Size(1479, 168);
			this->textBox_result_information->TabIndex = 6;
			// 
			// textBox_reaction_information
			// 
			this->textBox_reaction_information->Location = System::Drawing::Point(6, 65);
			this->textBox_reaction_information->Multiline = true;
			this->textBox_reaction_information->Name = L"textBox_reaction_information";
			this->textBox_reaction_information->ReadOnly = true;
			this->textBox_reaction_information->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->textBox_reaction_information->Size = System::Drawing::Size(1479, 174);
			this->textBox_reaction_information->TabIndex = 5;
			// 
			// MyForm
			// 
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
			this->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"$this.BackgroundImage")));
			this->ClientSize = System::Drawing::Size(1515, 910);
			this->Controls->Add(this->groupBox2);
			this->Controls->Add(this->groupBox1);
			this->Controls->Add(this->button_collapse);
			this->Controls->Add(this->button_collapse_into_window);
			this->Controls->Add(this->button_close);
			this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->ForeColor = System::Drawing::Color::White;
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Margin = System::Windows::Forms::Padding(5);
			this->Name = L"MyForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Chemistry Calculator";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			this->groupBox1->ResumeLayout(false);
			this->groupBox1->PerformLayout();
			this->groupBox4->ResumeLayout(false);
			this->groupBox4->PerformLayout();
			this->groupBox3->ResumeLayout(false);
			this->groupBox3->PerformLayout();
			this->groupBox2->ResumeLayout(false);
			this->groupBox2->PerformLayout();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void button_close_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	private: System::Void button_close_MouseEnter(System::Object^ sender, System::EventArgs^ e) {
		button_close->BackColor = Color::Red;
	}
	private: System::Void button_collapse_into_window_Click(System::Object^ sender, System::EventArgs^ e) {
		if (this->WindowState == FormWindowState::Maximized) {
			this->WindowState = FormWindowState::Normal;
			this->Width = myWidth;
			this->Height = myHeigth;
			button_collapse_into_window->Text = L"⬜";
		}
		else {
			myWidth = this->Width;
			myHeigth = this->Height;
			this->WindowState = FormWindowState::Maximized;
			button_collapse_into_window->Text = L"❐";
		}
	}
	private: System::Void button_collapse_into_window_MouseEnter(System::Object^ sender, System::EventArgs^ e) {
		button_collapse_into_window->BackColor = Color::DarkGray;
	}
	private: System::Void button_collapse_Click(System::Object^ sender, System::EventArgs^ e) {
		this->WindowState = FormWindowState::Minimized;
	}
	private: System::Void button_collapse_MouseEnter(System::Object^ sender, System::EventArgs^ e) {
		button_collapse->BackColor = Color::DarkGray;
	}
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
		this->ControlBox = false;
	}
	private: System::Void button_clear_Click(System::Object^ sender, System::EventArgs^ e) {
		comboBox_A->Text = "";
		comboBox_B->Text = "";
		textBox_result->Clear();
		textBox_reaction_information->Clear();
		textBox_result_information->Clear();
	}
	private: System::Void radioButtons1_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
		comboBox_A->Text = "";
		comboBox_A->Items->Clear();
		if (radioButton_elements1->Checked) {
			comboBox_A->Items->AddRange(element);
		}
		if (radioButton_oxides1->Checked) {
			comboBox_A->Items->AddRange(oxides);
		}
		if (radioButton_bases1->Checked) {
			comboBox_A->Items->AddRange(bases);
		}
		if (radioButton_acids1->Checked) {
			comboBox_A->Items->AddRange(acids);
		}
		if (radioButton_salts1->Checked) {
			comboBox_A->Items->AddRange(salts);
		}
	}
	private: System::Void radioButtons2_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
		comboBox_B->Text = "";
		comboBox_B->Items->Clear();
		if (radioButton_elements2->Checked) {
			comboBox_B->Items->AddRange(element);
		}
		if (radioButton_oxides2->Checked) {
			comboBox_B->Items->AddRange(oxides);
		}
		if (radioButton_bases2->Checked) {
			comboBox_B->Items->AddRange(bases);
		}
		if (radioButton_acids2->Checked) {
			comboBox_B->Items->AddRange(acids);
		}
		if (radioButton_salts2->Checked) {
			comboBox_B->Items->AddRange(salts);
		}
	}
	private: System::Void comboBoxes_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		comboBox_A->TextChanged -= gcnew System::EventHandler(this, &MyForm::comboBoxes_TextChanged);
		comboBox_B->TextChanged -= gcnew System::EventHandler(this, &MyForm::comboBoxes_TextChanged);

		array<String^>^ currentArray1 = GetCurrentArrayForComboBox_A();
		array<String^>^ currentArray2 = GetCurrentArrayForComboBox_B();

		if (currentArray1 != nullptr) {
			String^ searchText = comboBox_A->Text;
			comboBox_A->Items->Clear();

			if (String::IsNullOrWhiteSpace(searchText)) {
				comboBox_A->Items->AddRange(currentArray1);
			}
			else {
				for each (String ^ item in currentArray1) {
					if (item->IndexOf(searchText, 0, StringComparison::CurrentCultureIgnoreCase) >= 0) {
						comboBox_A->Items->Add(item);
					}
				}
			}

			comboBox_A->Text = searchText;
			comboBox_A->SelectionStart = comboBox_A->Text->Length;
		}

		if (currentArray2 != nullptr) {
			String^ searchText = comboBox_B->Text;
			comboBox_B->Items->Clear();

			if (String::IsNullOrWhiteSpace(searchText)) {
				comboBox_B->Items->AddRange(currentArray2);
			}
			else {
				for each(String ^ item in currentArray2) {
					if (item->IndexOf(searchText, 0, StringComparison::CurrentCultureIgnoreCase) >= 0) {
						comboBox_B->Items->Add(item);
					}
				}
			}

			comboBox_B->Text = searchText;
			comboBox_B->SelectionStart = comboBox_B->Text->Length;
		}
		comboBox_A->TextChanged += gcnew System::EventHandler(this, &MyForm::comboBoxes_TextChanged);
		comboBox_B->TextChanged += gcnew System::EventHandler(this, &MyForm::comboBoxes_TextChanged);
	}
	private: array<String^>^ GetCurrentArrayForComboBox_A() {
		if (radioButton_elements1->Checked) return element;
		if (radioButton_oxides1->Checked) return oxides;
		if (radioButton_bases1->Checked) return bases;
		if (radioButton_acids1->Checked) return acids;
		if (radioButton_salts1->Checked) return salts;
		return nullptr;
	}
	private: array<String^>^ GetCurrentArrayForComboBox_B() {
		if (radioButton_elements2->Checked) return element;
		if (radioButton_oxides2->Checked) return oxides;
		if (radioButton_bases2->Checked) return bases;
		if (radioButton_acids2->Checked) return acids;
		if (radioButton_salts2->Checked) return salts;
		return nullptr;
	}
	private: System::Void button_react_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ r1 = comboBox_A->Text;
		String^ r2 = comboBox_B->Text;

		bool found = false;
		for each (Reactions ^ r in allReactions) {
			if ((r->reactant1 == r1 && r->reactant2 == r2) ||
				(r->reactant1 == r2 && r->reactant2 == r1)) {

				textBox_result->Text = r->product;
				textBox_reaction_information->Text = r->reaction_info;
				textBox_result_information->Text = r->product_info;
				found = true;
				break;
			}
		}

		if (!found) {
			textBox_result->Text = "Реакция не найдена";
			textBox_reaction_information->Clear();
			textBox_result_information->Clear();
		}
	}
	private: System::Void button_collapse_MouseLeave(System::Object^ sender, System::EventArgs^ e) {
		button_collapse->BackColor = Color::Transparent;
	}
    private: System::Void button_collapse_into_window_MouseLeave(System::Object^ sender, System::EventArgs^ e) {
		button_collapse_into_window->BackColor = Color::Transparent;
	}
    private: System::Void button_close_MouseLeave(System::Object^ sender, System::EventArgs^ e) {
		button_close->BackColor = Color::Transparent;
	}
};
}
