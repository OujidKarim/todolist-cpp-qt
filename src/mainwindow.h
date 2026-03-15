#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include "task.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addTaskButton_clicked();
    void on_editTaskButton_clicked();
    void on_deleteTaskButton_clicked();
    void on_taskListWidget_itemChanged(QListWidgetItem *item);
    void on_searchLineEdit_textChanged(const QString &arg1);
    void on_categoryFilterComboBox_currentIndexChanged(int index);
    void on_sortComboBox_currentIndexChanged(int index);
    void on_actionImport_triggered();
    void on_actionExport_triggered();

private:
    void updateTaskList();
    void loadTasks();
    void saveTasks();
    void updateCategories();

    Ui::MainWindow *ui;
    QList<Task> m_tasks;
};
#endif // MAINWINDOW_H
