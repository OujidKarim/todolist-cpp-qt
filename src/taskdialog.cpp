#include "taskdialog.h"
#include "ui_taskdialog.h"

TaskDialog::TaskDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TaskDialog)
{
    ui->setupUi(this);

    ui->priorityComboBox->addItem("High");
    ui->priorityComboBox->addItem("Medium");
    ui->priorityComboBox->addItem("Low");

    ui->dueDateTimeEdit->setDateTime(QDateTime::currentDateTime());
    ui->dueDateTimeEdit->setEnabled(false);

    connect(ui->dueDateCheckBox, &QCheckBox::toggled, ui->dueDateTimeEdit, &QDateTimeEdit::setEnabled);
}

TaskDialog::~TaskDialog()
{
    delete ui;
}

Task TaskDialog::task() const
{
    Task task;
    task.setTitle(ui->titleLineEdit->text());
    task.setDescription(ui->descriptionTextEdit->toPlainText());
    task.setPriority(static_cast<Task::Priority>(ui->priorityComboBox->currentIndex()));
    
    if (ui->dueDateCheckBox->isChecked()) {
        task.setDueDate(ui->dueDateTimeEdit->dateTime());
    } else {
        task.setDueDate(QDateTime()); // Invalid QDateTime
    }
    
    task.setCategory(ui->categoryLineEdit->text());
    return task;
}

void TaskDialog::setTask(const Task &task)
{
    ui->titleLineEdit->setText(task.title());
    ui->descriptionTextEdit->setPlainText(task.description());
    ui->priorityComboBox->setCurrentIndex(static_cast<int>(task.priority()));
    
    if (task.dueDate().isValid()) {
        ui->dueDateCheckBox->setChecked(true);
        ui->dueDateTimeEdit->setDateTime(task.dueDate());
        ui->dueDateTimeEdit->setEnabled(true);
    } else {
        ui->dueDateCheckBox->setChecked(false);
        ui->dueDateTimeEdit->setDateTime(QDateTime::currentDateTime());
        ui->dueDateTimeEdit->setEnabled(false);
    }
    
    ui->categoryLineEdit->setText(task.category());
}
