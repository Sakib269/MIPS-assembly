#pragma once
#ifndef VIRTUALMACHINEGUI_HPP
#define VIRTUALMACHINEGUI_HPP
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
	VirtualMachineGUI::VirtualMachineGUI(QWidget* parent = nullptr) : QWidget(parent)
	{
		VirtualMachineGUI::createWidgets();
		VirtualMachineGUI::setupLayout();
		VirtualMachineGUI::connectSignals();
	}
	void VirtualMachineGUI::load(QString filename) {
		QFile file(filename);
		QString content;
		simmips::VirtualMachine vm;
		simmips::ParseError error;
		simmips::TokenList list;
		if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
			status->setText("Error: Cannot open file.");
			return;
		}

		QTextStream in(&file);
		std::stringstream input;
		while (!in.atEnd()) {
			input << in.readLine().toStdString() << '\n';
			content.append(in.readLine()).append('\n');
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
		VirtualMachineGUI::updateTextView();
		status->setText("Ok");
		QStandardItemModel* registersModel = new QStandardItemModel(this);
		registersModel->setHorizontalHeaderLabels(QStringList() << "Number" << "Alias" << "Value(Hex)");
		QList<QString> specialRegisterNames = { "$pc", "$hi", "$lo" };
		registersModel->setItem(0, 1, new QStandardItem(specialRegisterNames[0]));
		registersModel->setItem(1, 1, new QStandardItem(specialRegisterNames[1]));
		registersModel->setItem(2, 1, new QStandardItem(specialRegisterNames[2]));
		for (int i = 32; i < 35; ++i) {
			uint32_t value = vm.getRegister(static_cast<simmips::RegisterKind>(i));
			registersModel->setItem(i, 2, new QStandardItem(QString::number(value, 16).toUpper()));
		}
		for (int i = 0; i < 32; ++i) {
			QString registerName = alias[i];
			QString registerNumber = numbers[i];
			uint32_t value = vm.getRegister(static_cast<simmips::RegisterKind>(i));

			registersModel->setItem(i, 0, new QStandardItem(registerNumber));
			registersModel->setItem(i, 1, new QStandardItem(registerName));
			registersModel->setItem(i, 2, new QStandardItem(QString::number(value, 16).toUpper()));
		}
		registers->setModel(registersModel);
		QStandardItemModel* memoryModel = new QStandardItemModel(this);
		memoryModel->setHorizontalHeaderLabels(QStringList() << "Address(Hex)" << "Value(Hex)");
		for (int i = 0; i < vm.getMemorySize(); ++i) {
			uint32_t memoryAddress = i;
			uint32_t memoryValue = vm.getMemoryByte(i);

			QString memoryAddressHex = QString::number(memoryAddress, 16).toUpper();
			QString memoryValueHex = QString::number(memoryValue, 16).toUpper();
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
	simmips::VirtualMachine vm;
	QStandardItemModel* rModel;
	QStandardItemModel* mModel;
	void VirtualMachineGUI::createWidgets()
	{
		text = new QPlainTextEdit(this);
		text->setObjectName("text");

		registers = new QTableView(this);
		registers->setObjectName("registers");

		memory = new QTableView(this);
		memory->setObjectName("memory");

		status = new QLineEdit(this);
		status->setObjectName("status");

		step = new QPushButton("Step", this);
		step->setObjectName("step");
	}
	void VirtualMachineGUI::setupLayout() {
		// Set up the layout for the custom widget here
		QHBoxLayout* tablesLayout = new QHBoxLayout;
		tablesLayout->addWidget(text);
		tablesLayout->addWidget(registers);
		tablesLayout->addWidget(memory);

		QVBoxLayout* mainLayout = new QVBoxLayout;
		mainLayout->addLayout(tablesLayout);
		mainLayout->addWidget(status);
		mainLayout->addWidget(step);

		// Set the main layout for the widget
		setLayout(mainLayout);
	}

	void VirtualMachineGUI::connectSignals() {
		// Connect the step button's clicked signal to the onStepClicked slot
		connect(step, &QPushButton::clicked, this, &VirtualMachineGUI::onStepClicked);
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


	void VirtualMachineGUI::updateTextView() {
		// Get the current PC value
		int pc = vm.getRegister(simmips::RegisterPC);

		// Find the line number corresponding to the current PC value
		int lineNumber = vm.findLineNumber(pc);

		if (lineNumber == -1) {
			// The PC value was not found in the map, handle the error as needed
			return;
		}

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

	void VirtualMachineGUI::updateRegisterTable()
	{
		// Update the register table with the new values
		// This code is similar to what you have in the load() function for filling the register table
		for (int i = 32; i < 35; ++i) {
			uint32_t value = vm.getRegister(static_cast<simmips::RegisterKind>(i));
			rModel->setItem(i, 2, new QStandardItem(QString::number(value, 16).toUpper()));
		}
		for (int i = 0; i < 32; ++i) {
			uint32_t value = vm.getRegister(static_cast<simmips::RegisterKind>(i));
			rModel->setItem(i, 2, new QStandardItem(QString::number(value, 16).toUpper()));
		}
		registers->setModel(rModel);
	}

	void VirtualMachineGUI::updateMemoryTable() {
		for (int i = 0; i < vm.getMemorySize(); ++i) {
			uint32_t memoryValue = vm.getMemoryByte(i);
			mModel->setItem(i, 1, new QStandardItem(QString::number(memoryValue, 16).toUpper()));
		}
		memory->setModel(mModel);
	}
private slots:

	void VirtualMachineGUI::onStepClicked() {
		try {
			// Step the virtual machine
			vm.step();

			// Update the text view, register table, and memory table
			VirtualMachineGUI::updateTextView();
			VirtualMachineGUI::updateRegisterTable();
			VirtualMachineGUI::updateMemoryTable();

		}
		catch (const std::exception& e) {
			// If there's an error, display the error message in the status widget
			status->setText(QString("Error: Vm is in error state").arg(e.what()));
		}
	}
};
#endif