#include "formatting/QtUiText.h"
#include "ui/LevelingDecisionDialog.h"
#include "ui/EditorUi.h"
#include <QAbstractTableModel>
#include <QDialogButtonBox>
#include <QHeaderView>
#include <QLabel>
#include <QPlainTextEdit>
#include <QSplitter>
#include <QTableView>
#include <QVBoxLayout>
namespace ppm {
namespace {
QString q(const std::string &s) {
    return QString::fromUtf8(s);
}
QString actionLabel(const std::string &s) {
    if (s == "adopt")
        return uiText("채택");
    if (s == "release")
        return uiText("해제");
    if (s == "invalidate")
        return uiText("입력 변경으로 무효화");
    return s == "undo" ? uiText("실행 취소") : uiText("다시 실행");
}
QString scope(const std::optional<LevelingSelection> &plan, const std::optional<LevelingSelection> &remaining) {
    return plan ? uiText("계획") : remaining ? uiText("잔여 예측") : uiText("논리 일정");
}
QString settings(const std::optional<LevelingSelection> &plan, const std::optional<LevelingSelection> &remaining) {
    const auto &s = plan ? plan : remaining;
    if (!s)
        return uiText("논리 일정");
    const QString priority = s->priority == "task-order"       ? uiText("작업 순서")
                             : s->priority == "shortest-first" ? uiText("짧은 작업 우선")
                                                               : uiText("긴 작업 우선");
    return scope(plan, remaining) + " · " + priority + uiText(" · 탐색 ") + QString::number(s->horizonWorkDays) +
           uiText(" 근무일\n정책: ") + q(s->policy) + uiText("\n채택 시각 (UTC): ") + q(s->adoptedAt) +
           uiText("\n채택 사유: ") + q(s->reason) + uiText("\n채택 원본: ") + q(s->sourceDocumentId) + " / revision " +
           QString::number(s->sourceRevision);
}
class DecisionModel final : public QAbstractTableModel {
public:
    explicit DecisionModel(QObject *parent) : QAbstractTableModel(parent) {}
    void reset(std::shared_ptr<const Project> p) {
        beginResetModel();
        project = std::move(p);
        endResetModel();
    }
    int rowCount(const QModelIndex &parent = {}) const override {
        return !parent.isValid() && project ? int(project->levelingDecisions.size()) : 0;
    }
    int columnCount(const QModelIndex &parent = {}) const override {
        return parent.isValid() ? 0 : 6;
    }
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override {
        if (role != Qt::DisplayRole)
            return {};
        if (orientation == Qt::Vertical)
            return section + 1;
        const QStringList headers{uiText("기록 시각 (UTC)"), uiText("동작"),
                                  uiText("일정 전환"),       uiText("사유"),
                                  uiText("원본 문서"),       uiText("Revision 전환")};
        return headers.value(section);
    }
    QVariant data(const QModelIndex &index, int role) const override {
        if (!index.isValid() || index.row() < 0 || index.row() >= rowCount() ||
            (role != Qt::DisplayRole && role != Qt::ToolTipRole))
            return {};
        const auto &e = project->levelingDecisions[std::size_t(index.row())];
        switch (index.column()) {
        case 0:
            return q(e.recordedAt);
        case 1:
            return actionLabel(e.action);
        case 2:
            return scope(e.beforePlan, e.beforeRemaining) + " → " + scope(e.afterPlan, e.afterRemaining);
        case 3:
            return q(e.reason);
        case 4:
            return q(e.sourceDocumentId);
        case 5:
            return QString::number(e.sourceRevision) + " → " + QString::number(e.recordedRevision);
        default:
            return {};
        }
    }
    std::shared_ptr<const Project> project;
};
} // namespace
LevelingDecisionDialog::LevelingDecisionDialog(Document &document, QWidget *parent)
    : QDialog(parent), document_(document) {
    setObjectName("levelingDecisionDialog");
    setWindowTitle(uiText("평준화 결정 이력"));
    resize(1060, 680);
    auto *layout = new QVBoxLayout(this);
    auto *note = new QLabel(uiText("채택·해제·자동 무효화와 실행 취소/다시 실행을 기록 순서로 보존합니다. "
                                   "행을 선택하면 변경 전후의 설정과 출처를 확인할 수 있습니다."),
                            this);
    note->setWordWrap(true);
    layout->addWidget(note);
    auto *summary = new QLabel(this);
    summary->setObjectName("levelingDecisionSummary");
    summary->setWordWrap(true);
    layout->addWidget(summary);
    auto *splitter = new QSplitter(Qt::Vertical, this);
    auto *table = new QTableView(splitter);
    table->setObjectName("levelingDecisionTable");
    auto *model = new DecisionModel(table);
    table->setModel(model);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setWordWrap(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    const int widths[]{180, 160, 180, 250, 240, 130};
    for (int c = 0; c < 6; ++c)
        table->setColumnWidth(c, widths[c]);
    auto *detail = new QPlainTextEdit(splitter);
    detail->setObjectName("levelingDecisionDetail");
    detail->setReadOnly(true);
    splitter->setSizes({320, 250});
    layout->addWidget(splitter, 1);
    connect(table->selectionModel(), &QItemSelectionModel::currentRowChanged, this,
            [model, detail](const QModelIndex &index) {
                if (!index.isValid() || !model->project) {
                    detail->clear();
                    return;
                }
                const auto &e = model->project->levelingDecisions.at(std::size_t(index.row()));
                detail->setPlainText(actionLabel(e.action) + " · " + q(e.recordedAt) + uiText(" (UTC)\n사유: ") +
                                     q(e.reason) + uiText("\n결정 ID: ") + q(e.id) + uiText("\n이전 결정 ID: ") +
                                     q(e.previousEntryId) + uiText("\n원본 문서: ") + q(e.sourceDocumentId) +
                                     " / revision " + QString::number(e.sourceRevision) + " → " +
                                     QString::number(e.recordedRevision) + uiText("\n\n변경 전 (상태일: ") +
                                     (e.beforeStatusAt ? q(*e.beforeStatusAt) : uiText("없음")) + ")\n" +
                                     settings(e.beforePlan, e.beforeRemaining) + uiText("\n\n변경 후 (상태일: ") +
                                     (e.afterStatusAt ? q(*e.afterStatusAt) : uiText("없음")) + ")\n" +
                                     settings(e.afterPlan, e.afterRemaining));
            });
    const auto refresh = [this, model, table, detail, summary] {
        model->reset(document_.snapshot());
        detail->clear();
        summary->setText(model->rowCount()
                             ? uiText("기록 ") + QString::number(model->rowCount()) + uiText("건 · ") +
                                   q(model->project->name)
                             : uiText("기록이 없습니다. 이전 버전의 채택은 다음 설정 변경부터 기록합니다."));
        if (model->rowCount()) {
            table->setCurrentIndex(model->index(model->rowCount() - 1, 0));
            table->scrollToBottom();
        }
    };
    subscription_ = document_.subscribe([refresh](Document::Event) { refresh(); });
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
    refresh();
    prepareEditorDialog(*this);
}
LevelingDecisionDialog::~LevelingDecisionDialog() {
    document_.unsubscribe(subscription_);
}
} // namespace ppm
