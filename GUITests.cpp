#include <QTest>

#include "test_config.hpp"
#include "VirtualMachineGUI.hpp"
#include "VirtualMachine.hpp"

class GUITests : public QObject {
  Q_OBJECT

private slots:
	void testStep();
	void testStep2();
	void testRunandBreak();
	void testMemory();
  // TODO: define tests here
	
private:

};
void GUITests::testStep()
{
	VirtualMachineGUI gui;
	gui.load("C:/Users/sakib/source/repos/Software Design/ece3574-sp23-simmips-Sakib269/tests/vm/test04.asm");

	QPushButton* stepButton = gui.findChild<QPushButton*>("step"); 
	QVERIFY(stepButton != nullptr);

	QTest::mouseClick(stepButton, Qt::LeftButton);

	QCOMPARE(gui.getRegisterValue(simmips::RegisterKind::RegisterPC), 1); 
}
void GUITests::testStep2()
{
	VirtualMachineGUI gui;
	gui.load("C:/Users/sakib/source/repos/Software Design/ece3574-sp23-simmips-Sakib269/tests/vm/test04.asm"); 

	
	QPushButton* stepButton = gui.findChild<QPushButton*>("step");
	QVERIFY(stepButton != nullptr);

	
	QTest::mouseClick(stepButton, Qt::LeftButton);
	QTest::mouseClick(stepButton, Qt::LeftButton);

	
	QCOMPARE(gui.getRegisterValue(simmips::RegisterKind::RegisterPC), 2); 
}
void GUITests::testRunandBreak()
{
	VirtualMachineGUI gui;
	gui.load("C:/Users/sakib/source/repos/Software Design/ece3574-sp23-simmips-Sakib269/tests/vm/test04.asm"); 

	
	QPushButton* runButton = gui.findChild<QPushButton*>("run");
	QPushButton* breakButton = gui.findChild<QPushButton*>("break");
	QVERIFY(runButton != nullptr);
	QVERIFY(breakButton != nullptr);

	
	QTest::mouseClick(runButton, Qt::LeftButton);
	QTest::mouseClick(breakButton, Qt::LeftButton);

	
	QCOMPARE(gui.getRegisterValue(simmips::RegisterKind::RegisterPC), 0); 
}
void GUITests::testMemory()
{
	VirtualMachineGUI gui;
	gui.load("C:/Users/sakib/source/repos/Software Design/ece3574-sp23-simmips-Sakib269/tests/vm/test06.asm");


	QPushButton* runButton = gui.findChild<QPushButton*>("run");
	QPushButton* breakButton = gui.findChild<QPushButton*>("break");
	QVERIFY(runButton != nullptr);
	QVERIFY(breakButton != nullptr);


	QTest::mouseClick(runButton, Qt::LeftButton);
	QTest::mouseClick(breakButton, Qt::LeftButton);


	QCOMPARE(gui.getMemoryValue(0), 31); 
}
// implement tests here

QTEST_MAIN(GUITests)
#include "GUITests.moc"

