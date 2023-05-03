#pragma once
#include "VirtualMachine.hpp"
#include "VirtualMachineInterface.hpp"
#include "Parser.hpp"
#include "Token.hpp"
#include "Lexer.hpp"
#include <QApplication>
#include <QLabel>
#include <QWidget>
#include <QPlainTextEdit>
#include <QTableView>
#include <QLineEdit>
#include <QPushButton>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QTimer>
#include <QStandardItemModel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <string>
#include <iomanip>
#include <fstream>
#include <sstream>


class VirtualMachineGUI : public QWidget {
	Q_OBJECT

public:
	VirtualMachineGUI(QWidget* parent = nullptr) : QWidget(parent)
	{
		createWidgets();
		setupLayout();
		connectSignals();
	}
	void load(QString filename) {
		QFile file(filename);
		QString content;
		if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
			status->setText("Error: Cannot open file.");
			return;
		}

		QTextStream in(&file);
		std::stringstream input;
		while (!in.atEnd()) {
			QString line = in.readLine();
			if (!line.trimmed().isEmpty()) {
				input << line.toStdString() << '\n';
				content.append(line).append('\n');
			}
		}
		try
		{
			list = simmips::tokenize(input);
			error = simmips::parseVM(list).first;
		}
		catch (const std::exception& e) {
			status->setText(QString("Error: Error In Parse").arg(e.what()));
			return;
		}
		vm = simmips::parseVM(list).second;
		text->setPlainText(content);
		text->setReadOnly(true);
		text->setStyleSheet("QTextEdit { selection-background-color: yellow; }");
		updateTextView();
		status->setText("Ok");
		registersModel->setHorizontalHeaderLabels(QStringList() << "Number" << "Alias" << "Value(Hex)");
		QList<QString> specialRegisterNames = { "$pc", "$hi", "$lo" };
		registersModel->setItem(0, 1, new QStandardItem(specialRegisterNames[0]));
		registersModel->setItem(1, 1, new QStandardItem(specialRegisterNames[1]));
		registersModel->setItem(2, 1, new QStandardItem(specialRegisterNames[2]));
		for (int i = 32; i < 35; ++i) {
			int32_t value = vm.getRegister(static_cast<simmips::RegisterKind>(i));
			QString valueHex = QString::asprintf("0x%08X", value);
			if (i == 32)
			{
				registersModel->setItem(0, 2, new QStandardItem(valueHex));
			}
			if (i == 33)
			{
				registersModel->setItem(1, 2, new QStandardItem(valueHex));
			}
			if (i == 34)
			{
				registersModel->setItem(2, 2, new QStandardItem(valueHex));
			}
		}
		for (int i = 0; i < 35; ++i) {
			QString registerName = alias[i];
			QString registerNumber = numbers[i];
			int32_t value = vm.getRegister(static_cast<simmips::RegisterKind>(i));
			QString valueHex = QString::asprintf("0x%08X", value);
			registersModel->setItem(i, 0, new QStandardItem(registerNumber));
			registersModel->setItem(i, 1, new QStandardItem(registerName));
			if (i < 32)
			{
				registersModel->setItem(3 + i, 2, new QStandardItem(valueHex));
			}

		}
		registers->setModel(registersModel);
		memoryModel->setHorizontalHeaderLabels(QStringList() << "Address(Hex)" << "Value(Hex)");
		for (uint32_t i = 0; i < vm.getMemorySize(); ++i) {
			int32_t memoryAddress = i;
			int32_t memoryValue = vm.getMemoryByte(i);

			QString memoryAddressHex = QString::asprintf("0x%08X", memoryAddress);
			QString memoryValueHex = QString::asprintf("0x%02X", memoryValue);
			memoryModel->setItem(i, 0, new QStandardItem(memoryAddressHex));
			memoryModel->setItem(i, 1, new QStandardItem(memoryValueHex));
		}
		memory->setModel(memoryModel);
	}

private:
	QPlainTextEdit* text;
	QTableView* registers;
	QTableView* memory;
	QLineEdit* status;
	QPushButton* step;
	QPushButton* run;
	QPushButton* Break;
	QLabel* statusLabel;
	QTimer* timer;
	simmips::VirtualMachine vm;
	simmips::ParseError error;
	simmips::TokenList list;
	bool running;
	QStandardItemModel* registersModel = new QStandardItemModel(this);
	QStandardItemModel* memoryModel = new QStandardItemModel(this);
	void createWidgets()
	{
		text = new QPlainTextEdit(this);
		text->setObjectName("text");

		registers = new QTableView(this);
		registers->setObjectName("registers");

		memory = new QTableView(this);
		memory->setObjectName("memory");

		statusLabel = new QLabel("Status:", this);
		status = new QLineEdit(this);
		status->setObjectName("status");

		step = new QPushButton("Step", this);
		step->setObjectName("step");

		run = new QPushButton("run", this);
		run->setObjectName("run");

		Break = new QPushButton("break", this);
		Break->setObjectName("break");

		timer = new QTimer(this);
		timer->setSingleShot(false);
		running = false;
	}
	void setupLayout() {
		// Set up the layout for the custom widget here
		QHBoxLayout* tablesLayout = new QHBoxLayout;
		QHBoxLayout* statusLayout = new QHBoxLayout;
		QHBoxLayout* buttonsLayout = new QHBoxLayout;
		statusLayout->addWidget(statusLabel);
		statusLayout->addWidget(status, 1);
		tablesLayout->addWidget(text);
		tablesLayout->addWidget(registers);
		tablesLayout->addWidget(memory);
		buttonsLayout->addWidget(step); // Add the step button to the buttons layout
		buttonsLayout->addWidget(run);  // Add the run button to the buttons layout
		buttonsLayout->addWidget(Break);

		QVBoxLayout* mainLayout = new QVBoxLayout;
		mainLayout->addLayout(tablesLayout);
		mainLayout->addLayout(statusLayout);
		mainLayout->addLayout(buttonsLayout);
		mainLayout->addWidget(step);
		mainLayout->addWidget(run);
		mainLayout->addWidget(Break);


		// Set the main layout for the widget
		setLayout(mainLayout);
	}

	void connectSignals() {
		// Connect the step button's clicked signal to the onStepClicked slot
		connect(step, &QPushButton::clicked, this, &VirtualMachineGUI::onStepClicked);
		connect(run, &QPushButton::clicked, this, &VirtualMachineGUI::on_run_clicked);
		connect(Break, &QPushButton::clicked, this, &VirtualMachineGUI::on_break_clicked);
		connect(timer, &QTimer::timeout, this, &VirtualMachineGUI::on_timer_timeout);
	}
	const QStringList numbers = {
	"", "", "",
	"$0", "$1", "$2", "$3", "$4", "$5", "$6", "$7",
	"$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
	"$16", "$17", "$18", "$19", "$20", "$21", "$22", "$23",
	"$24", "$25", "$26", "$27", "$28", "$29", "$30", "$31"
	};

	const QStringList alias = {
		"pc", "hi", "lo",
		"$zero", "$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3",
		"$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
		"$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
		"$t8", "$t9", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra"
	};

	// Add other necessary member functions here


	void updateTextView() {
		// Get the current PC value
		int pc = vm.getRegister(simmips::RegisterPC);

		// Find the line number corresponding to the current PC value
		int lineNumber = vm.findLineNumber(pc);

		// Remove the previous highlighted line
		QTextCursor cursor(text->document());
		cursor.movePosition(QTextCursor::Start);
		QTextCharFormat format;
		format.setBackground(Qt::transparent);
		for (int i = 0; i < text->document()->lineCount(); ++i) {
			cursor.select(QTextCursor::LineUnderCursor);
			cursor.setCharFormat(format);
			cursor.movePosition(QTextCursor::Down);
		}

		// Highlight the line number based on the PC value
		cursor.movePosition(QTextCursor::Start);
		cursor.movePosition(QTextCursor::Down, QTextCursor::MoveAnchor, lineNumber);
		format.setBackground(Qt::yellow);
		cursor.setCharFormat(format);
		cursor.select(QTextCursor::LineUnderCursor);
		text->setTextCursor(cursor);
	}

	void updateRegisterTable()
	{
		//// Update the register table with the new values
		//// This code is similar to what you have in the load() function for filling the register table
		for (int i = 32; i < 35; ++i) {
			uint32_t value = vm.getRegister(static_cast<simmips::RegisterKind>(i));
			QString valueHex = QString::asprintf("0x%08X", value);
			if (i == 32)
			{
				registersModel->setItem(0, 2, new QStandardItem(valueHex));
			}
			if (i == 33)
			{
				registersModel->setItem(1, 2, new QStandardItem(valueHex));
			}
			if (i == 34)
			{
				registersModel->setItem(2, 2, new QStandardItem(valueHex));
			}
		}

		for (int i = 0; i < 32; ++i) {
			uint32_t value = vm.getRegister(static_cast<simmips::RegisterKind>(i));
			QString valueHex = QString::asprintf("0x%08X", value);
			registersModel->setItem(3 + i, 2, new QStandardItem(valueHex));
		}
	}

	void updateMemoryTable() {
		for (uint32_t i = 0; i < vm.getMemorySize(); ++i) {
			uint32_t memoryValue = vm.getMemoryByte(i);
			QString memoryValueHex = QString::asprintf("0x%02X", memoryValue);
			memoryModel->setItem(i, 1, new QStandardItem(memoryValueHex));
		}
	}
private slots:

	void onStepClicked() {
		try {
			vm.step();
		}
		catch (const std::exception& e) {
			qDebug() << "Exception caught in vm.step(): " << e.what();
		}
		if (vm.isError()) {
			status->setText("Error: " + QString::fromStdString(vm.getError()));
		}
		else
		{
			status->setText("Ok");
			updateTextView();
			updateRegisterTable();
			updateMemoryTable();
		}
	}
	void on_run_clicked() {
		if (!running)
		{
			running = true;
			timer->start(0); // Set the interval to zero
			// Disable widgets other than the break button
			text->setEnabled(false);
			registers->setEnabled(false);
			memory->setEnabled(false);
			status->setEnabled(false);
			step->setEnabled(false);
			run->setEnabled(false);
			Break->setEnabled(true);
		}
		

		// Disable all other widgets
		

		// Start the continuous execution of your program here, and call updateDisplayWidgets() whenever the simulator state changes.
	}

	void on_break_clicked() {

		if (running)
		{
			running = false;
			timer->stop();

			// Enable the widgets
			text->setEnabled(true);
			registers->setEnabled(true);
			memory->setEnabled(true);
			status->setEnabled(true);
			step->setEnabled(true);
			run->setEnabled(true);
			Break->setEnabled(false);
		}
		updateTextView();
	}
	void on_timer_timeout()
	{

		//Learned how to use timer from ChatGPT using bool
		if (running)
		{
			try
			{
				vm.step();
			}
			catch (const std::exception& e)
			{
				qDebug() << "Exception caught in vm.step(): " << e.what();
			}
			if (vm.isError())
			{
				status->setText("Error: " + QString::fromStdString(vm.getError()));
			}
			else
			{
				status->setText("Ok");
				updateRegisterTable();
				updateMemoryTable();
			}
		}
	}

};