#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QDateTime>

class Task
{
public:
    enum Priority {
        High,
        Medium,
        Low
    };

    Task(const QString &title = "",
         const QString &description = "",
         bool completed = false,
         Priority priority = Medium,
         const QDateTime &dueDate = QDateTime(),
         const QString &category = "");

    QString title() const;
    void setTitle(const QString &title);

    QString description() const;
    void setDescription(const QString &description);

    bool isCompleted() const;
    void setCompleted(bool completed);

    Priority priority() const;
    void setPriority(Priority priority);

    QDateTime dueDate() const;
    void setDueDate(const QDateTime &dueDate);

    QString category() const;
    void setCategory(const QString &category);

private:
    QString m_title;
    QString m_description;
    bool m_completed;
    Priority m_priority;
    QDateTime m_dueDate;
    QString m_category;
};

#endif // TASK_H
