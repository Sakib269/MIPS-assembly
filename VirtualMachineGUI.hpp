//#pragma once
//#ifndef VIRTUALMACHINEINTERFACE_HPP
//#define VIRTUALMACHINEINTERFACE_HPP
//#include <QWidget>
//#include <QPlainTextEdit>
//#include <QTableView>
//#include <QLineEdit>
//#include <QPushButton>
//#include <qwidget.h>
//
//
//class VirtualMachineGUI : public QWidget {
//	Q_OBJECT
//
//public:
//	VirtualMachineGUI::VirtualMachineGUI(QWidget* parent) : QWidget(parent)
//	{
//		createWidgets();
//		setupLayout();
//		connectSignals();
//	}
//
//private:
//	QPlainTextEdit* text;
//	QTableView* registers;
//	QTableView* memory;
//	QLineEdit* status;
//	QPushButton* step;
//
//	void VirtualMachineGUI::createWidgets()
//	{
//		text = new QPlainTextEdit(this);
//		text->setObjectName("text");
//
//		registers = new QTableView(this);
//		registers->setObjectName("registers");
//
//		memory = new QTableView(this);
//		memory->setObjectName("memory");
//
//		status = new QLineEdit(this);
//		status->setObjectName("status");
//
//		step = new QPushButton("Step", this);
//		step->setObjectName("step");
//	}
//	void VirtualMachineGUI::setupLayout() {
//		// Set up the layout for the custom widget here
//	}
//
//	void VirtualMachineGUI::connectSignals() {
//		// Connect the signals from the sub-widgets to the corresponding functionality
//	}
//
//	// Add other necessary member functions here
//};
//#endif