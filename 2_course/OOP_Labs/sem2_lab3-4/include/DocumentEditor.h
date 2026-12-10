#pragma once
#include <QPlainTextEdit>

class LineNumberArea;

// Аналог DocWindow из лекции 4. Диалоги остаются в главном окне.
class DocumentEditor : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit DocumentEditor(const QString& untitledName, QWidget* parent = nullptr);
    bool loadFile(const QString& path);
    bool saveFile(const QString& path);
    QString filePath() const { return path_; }
    QString displayName() const;
    QString lastError() const { return error_; }
    void setLineNumbersVisible(bool visible);
    bool lineNumbersVisible() const { return lineNumbersVisible_; }
    int lineNumberAreaWidth() const;
protected:
    void resizeEvent(QResizeEvent* event) override;
    void changeEvent(QEvent* event) override;
private:
    friend class LineNumberArea;
    void updateLineNumberAreaGeometry();
    void paintLineNumbers(QPaintEvent* event);
    LineNumberArea* lineNumberArea_;
    bool lineNumbersVisible_ = false;
    QString path_;
    QString untitledName_;
    QString error_;
};
