#include "task.h"

Task::Task(const QString &title,
           const QString &description,
           bool completed,
           Task::Priority priority,
           const QDateTime &dueDate,
           const QString &category)
    : m_title(title),
      m_description(description),
      m_completed(completed),
      m_priority(priority),
      m_dueDate(dueDate),
      m_category(category)
{
}

QString Task::title() const
{
    return m_title;
}

void Task::setTitle(const QString &title)
{
    m_title = title;
}

QString Task::description() const
{
    return m_description;
}

void Task::setDescription(const QString &description)
{
    m_description = description;
}

bool Task::isCompleted() const
{
    return m_completed;
}

void Task::setCompleted(bool completed)
{
    m_completed = completed;
}

Task::Priority Task::priority() const
{
    return m_priority;
}

void Task::setPriority(Task::Priority priority)
{
    m_priority = priority;
}

QDateTime Task::dueDate() const
{
    return m_dueDate;
}

void Task::setDueDate(const QDateTime &dueDate)
{
    m_dueDate = dueDate;
}

QString Task::category() const
{
    return m_category;
}

void Task::setCategory(const QString &category)
{
    m_category = category;
}
