#include "DocumentEditor.h"
#include <QFile>
#include <QFileInfo>
#include <QFontDatabase>
#include <QPainter>
#include <QPaintEvent>
#include <QResizeEvent>
#include <QSaveFile>
#include <QTextBlock>
#include <QTextStream>

// Отдельный виджет рисует номера, не добавляя их в текст документа.
// Подход соответствует примеру Code Editor из литературы методички.
class LineNumberArea : public QWidget
{
public:
    explicit LineNumberArea(DocumentEditor* editor) : QWidget(editor), editor_(editor)
    {
        setObjectName("lineNumberArea");
    }
    QSize sizeHint() const override { return {editor_->lineNumberAreaWidth(), 0}; }
protected:
    void paintEvent(QPaintEvent* event) override { editor_->paintLineNumbers(event); }
private:
    DocumentEditor* editor_;
};

DocumentEditor::DocumentEditor(const QString& name, QWidget* parent)
    : QPlainTextEdit(parent), lineNumberArea_(new LineNumberArea(this)), untitledName_(name)
{
    setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    setLineWrapMode(QPlainTextEdit::NoWrap);
    // Цвета поставляемого XML рассчитаны на светлую рабочую область.
    // Явная палитра сохраняет контраст и при тёмной теме Windows.
    QPalette colors = palette();
    colors.setColor(QPalette::Base, QColor("#ffffff"));
    colors.setColor(QPalette::Text, QColor("#202124"));
    colors.setColor(QPalette::Highlight, QColor("#c2dcff"));
    colors.setColor(QPalette::HighlightedText, QColor("#202124"));
    setPalette(colors);
    lineNumberArea_->hide();
    connect(this, &QPlainTextEdit::blockCountChanged, this,
            [this] { updateLineNumberAreaGeometry(); });
    connect(this, &QPlainTextEdit::updateRequest, this, [this](const QRect& rect, int dy) {
        if (dy != 0) lineNumberArea_->scroll(0, dy);
        else lineNumberArea_->update(0, rect.y(), lineNumberArea_->width(), rect.height());
    });
}

int DocumentEditor::lineNumberAreaWidth() const
{
    if (!lineNumbersVisible_) return 0;
    const int digits = QString::number(blockCount()).size();
    return 12 + digits * fontMetrics().horizontalAdvance(QLatin1Char('9'));
}

void DocumentEditor::setLineNumbersVisible(bool visible)
{
    lineNumbersVisible_ = visible;
    lineNumberArea_->setVisible(visible);
    updateLineNumberAreaGeometry();
}

void DocumentEditor::updateLineNumberAreaGeometry()
{
    const int width = lineNumberAreaWidth();
    setViewportMargins(width, 0, 0, 0);
    const QRect rect = contentsRect();
    lineNumberArea_->setGeometry(rect.left(), rect.top(), width, rect.height());
    lineNumberArea_->update();
}

void DocumentEditor::resizeEvent(QResizeEvent* event)
{
    QPlainTextEdit::resizeEvent(event);
    updateLineNumberAreaGeometry();
}

void DocumentEditor::changeEvent(QEvent* event)
{
    QPlainTextEdit::changeEvent(event);
    if (event->type() == QEvent::FontChange) updateLineNumberAreaGeometry();
}

void DocumentEditor::paintLineNumbers(QPaintEvent* event)
{
    QPainter painter(lineNumberArea_);
    painter.fillRect(event->rect(), QColor("#f1f3f4"));
    painter.setFont(font());
    painter.setPen(QColor("#5f6368"));
    // Рисуем только видимые блоки; contentOffset учитывает прокрутку.
    QTextBlock block = firstVisibleBlock();
    while (block.isValid()) {
        const qreal top = blockBoundingGeometry(block).translated(contentOffset()).top();
        if (top > event->rect().bottom()) break;
        const qreal bottom = top + blockBoundingRect(block).height();
        if (block.isVisible() && bottom >= event->rect().top()) {
            painter.drawText(0, qRound(top), lineNumberArea_->width() - 6,
                             fontMetrics().height(), Qt::AlignRight,
                             QString::number(block.blockNumber() + 1));
        }
        block = block.next();
    }
}

QString DocumentEditor::displayName() const
{
    return path_.isEmpty() ? untitledName_ : QFileInfo(path_).fileName();
}

bool DocumentEditor::loadFile(const QString& path)
{
    error_.clear();
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        error_ = file.errorString();
        return false;
    }
    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);
    const QString text = stream.readAll();
    if (stream.status() != QTextStream::Ok || file.error() != QFileDevice::NoError) {
        error_ = tr("Не удалось прочитать документ: %1").arg(file.errorString());
        return false;
    }
    setPlainText(text);
    path_ = QFileInfo(path).absoluteFilePath();
    document()->setModified(false);
    return true;
}

bool DocumentEditor::saveFile(const QString& path)
{
    error_.clear();
    // QSaveFile сначала пишет временный файл. commit заменяет оригинал
    // только после успешной записи, поэтому ошибка не обрежет старый файл.
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        error_ = file.errorString();
        return false;
    }
    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);
    stream << toPlainText();
    stream.flush();
    if (stream.status() != QTextStream::Ok || !file.commit()) {
        error_ = tr("Не удалось записать документ: %1").arg(file.errorString());
        return false;
    }
    path_ = QFileInfo(path).absoluteFilePath();
    document()->setModified(false);
    return true;
}
