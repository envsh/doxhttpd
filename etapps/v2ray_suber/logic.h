#ifndef V2RAY_SUBER_LOGIC_H
#define V2RAY_SUBER_LOGIC_H

#include <qobject.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qdatetime.h>
#include <qmap.h>

#ifdef QT3_BUILD
#include <qtable.h>
#include <qvaluelist.h>
typedef QTable V2Table;
typedef QValueList<int> V2IntList;
#else
#include <qtablewidget.h>
#include <qlist.h>
typedef QTableWidget V2Table;
typedef QList<int> V2IntList;
#endif

class QTextEdit;
class QLabel;
class QLineEdit;
class QPushButton;
class QProcess34;
class QCheckBox;
class QComboBox;
class QTimer;

/* 单个节点（来自订阅解析；字段覆盖持久化/配置生成/测速） */
struct V2Node {
    /* 身份（持久化/去重/选中恢复） */
    QString id;
    QString raw;        /* 原始分享链接 */
    QString proto;      /* vmess / vless / trojan / ss / hysteria2 */
    QString name;       /* URL 解码后的备注 */
    QString addr;
    QString port;

    /* 凭据 */
    QString uuid;       /* vmess/vless id；trojan password；ss password */
    QString aid;        /* vmess alterId */
    QString scy;        /* vmess security */
    QString method;     /* ss 加密方法 */

    /* 传输 */
    QString net;        /* tcp / ws / grpc / h2 / httpupgrade */
    QString path;
    QString host;
    QString serviceName;/* grpc serviceName */
    QString headerType; /* tcp header */

    /* 安全 */
    QString security;   /* none / tls / reality */
    QString sni;
    QString alpn;
    bool    allowInsecure;
    QString fp;         /* reality fingerprint */
    QString pbk;        /* reality publicKey */
    QString sid;        /* reality shortId */
    QString spx;        /* reality spiderX */
    QString flow;       /* vless xtls */

    /* 归属/生命周期 */
    QString sourceSub;
    QString updatedAt;

    /* 国家/地区 */
    QString country;      /* ISO：US/HK/JP... */
    QString countryName;  /* 中文名：美国/香港/日本 */
    QString geoSource;    /* emoji | name | geoip | lan */

    /* 测速：-2=未测，-1=失败，>0 毫秒 */
    int     tcpMs;
    int     realMs;
    QString testedAt;

    /* 当前 v2ray-core 能力 */
    bool    supported;

    /* 收藏 */
    bool    favorite;

    V2Node() : allowInsecure(false), tcpMs(-2), realMs(-2),
               supported(false), favorite(false) {}
};

#ifdef QT3_BUILD
typedef QValueList<V2Node> V2NodeList;
typedef QValueList<int> V2IndexList;
#else
typedef QList<V2Node> V2NodeList;
typedef QList<int> V2IndexList;
#endif

/* 内核类型：v2ray-core / Xray-core */
enum CoreKind { CoreV2ray = 0, CoreXray = 1 };

class V2RayLogic : public QObject {
    Q_OBJECT
public:
    V2RayLogic(QObject* parent);
    void setWidgets(QLineEdit* subEdit, V2Table* subList, V2Table* nodeList,
                    QLabel* coreState, QTextEdit* log,
                    QPushButton* startBtn, QPushButton* stopBtn);
    void setTestWidgets(QPushButton* tcpSel, QPushButton* realSel,
                        QPushButton* tcpAll, QPushButton* realAll, QPushButton* stopTest);
    void setRouteWidgets(QCheckBox* bypassCnCheck, QCheckBox* bypassLanCheck = 0);
    void setListenWidgets(QComboBox* addrBox, QLineEdit* portEdit);
    void setListenWidgets(QComboBox* addrBox, QLineEdit* socksPortEdit,
                          QLineEdit* httpPortEdit);
    void setUpdateWidgets(QPushButton* updBtn, QPushButton* updAllBtn, QLabel* nodeStatus);
    void setFavWidgets(V2Table* favList);
    void setTrafficWidget(QLabel* lbl);
    QString nodeCountryTip(int row) const;
    QString favCountryTip(int row) const;
    void setNodeViewWidgets(QLineEdit* filterEdit, QComboBox* sortBox);
    void setLogWidgets(QLabel* cntLabel, QLabel* sizeLabel,
                       QComboBox* levelBox, QLineEdit* filterEdit);
    void setAutoUpdateWidgets(QCheckBox* chk, QComboBox* freq);
    void setCoreWidgets(QPushButton* dlBtn);
    void setCoreTestWidgets(QLabel* socksIcon, QLabel* socksText,
                            QLabel* httpIcon, QLabel* httpText, QLabel* msg);
    void setCoreTestTimeWidget(QLabel* timeLabel);
    void flushTrafficTotals();
    void setCoreTestChips(int socksKind, const QString& socksText,
                          int httpKind, const QString& httpText);
    void setCoreTestTime(const QString& timeText);
    void saveTestResult();
    void restoreTestResult();
    void setCoreTestMessage(const QString& msg);
    void setActiveNodeWidget(QLabel* activeNodeLabel);
    void refreshActiveNodeLabel();
    void setCoreSelector(QComboBox* coreSelBox, QPushButton* redetectBtn);
    void refreshCoreState();
    void restoreCoreOnStartup();

public slots:
    void onSaveSettings();
    void onSaveAllOnQuit();
    void onAddSubscription();
    void onDelSubscription();
    void onUpdateSubscription();
    void onUpdateAllSubscriptions();
    void onDownloadCore();
    void onStartCore();
    void onStopCore();
    /* 启动失败判定已并入 onCoreStateTick 的连续周期检测 */
    void onCoreStarted();      /* started()/launchFinished()：刷新 PID/按钮/流量采样 */
    void onCoreError();        /* error()/errorOccurred()：启动或运行错误 */
    void onTestCoreGone();     /* 临时核心退出：此处才删除并推进下一个节点 */
    void advanceAfterTestCore();
    void onCoreStateTick();    /* 1s 状态同步（进程状态变化才刷新） */
    void onCopyNodeLink();
    void onShowNodeQr();
    void onShowFavQr();
    void onShowSubQr();
    void onTestLatency();
    void onTestTcpSelected();
    void onTestTcpAll();
    void onTestRealSelected();
    void onTestRealAll();
    void onStopTest();
    void onCopySubLink();
    void onSortByLatency();
    void onCleanFailedNodes();
    void onLookupCountrySelected();
    void onLookupCountryAll();
    void onClearGeoCache();
    void onTestPorts();
    void onTestGstatic();
    void onNodeSelectionChanged();
    void shutdownProcesses();
    void onRedetectCore();
    void onCoreKindChanged(int index);
    void onAutoUpdateTick();
    void onAutoUpdateSettingsChanged();
    void onToggleFavorite();
    /* 多选支持：节点表/收藏表选中集合（Qt3 QTable::MultiRow / Qt4 ExtendedSelection） */
    V2IndexList selectedNodeIndexes();
    V2IndexList selectedFavIndexes();
    QStringList selectedNodeIds();               /* 刷新后保持选择用 */
    void restoreNodeSelection(const QStringList& ids);
    void onStartFavCore();
    void onCopyFavLink();
    void onUnfavFav();
    void onNodeFilterChanged();
    void onLogLevelChanged();
    void onLogFilterChanged();
    void onLogCopy();
    void onLogSelectAll();
    void onLogClear();
    void onLogScrollTop();
    void onLogScrollBottom();
    void onNodeSortChanged();
    void onTrafficPoll();
    void onStatsExited();

signals:
    void nodesChanged();
    void testProgress(int done, int total, int nodeIndex);
    void testFinished();

private slots:
    void onSubOutput();
    void onSubErrOutput();
    void onSubFetched();
    void startNextPendingSub();   /* 延迟到下个事件循环启动，避免在子进程退出槽里重入 */
    void onCoreDlOutput();
    void onCoreDlErrOutput();
    void onCoreDlDone();
    void onCoreUnzipDone();
    void onCoreOutput();
    void onCoreErrOutput();
    void onCoreExit();
    void onCoreKillTimeout();
    void onLatOutput();
    void onLatErrOutput();
    void onLatExited();
    void onContinueTest();
    void onRealCoreReady();
    void onRealCurlExited();
    void onTestCoreOutput();
    void onTestCoreErrOutput();
    void waitTestCoreReady();
    void onDetectOutput();
    void onDetectExited();
    void onGeoOutput();
    void onGeoExited();
    void startNextGeo();
    void onProbeExited();
    void probeStartPort(int which);
    void probeStartGstatic(int which);

private:
    void showQrForNodeIndex(int idx);
    void rebuildLogView();
    void updateLogStats();
    QString baseDir() const;
    QString coreDir() const;
    QString coreBinaryPath() const;
    QString zipPath() const;
    QString xrayDir() const;
    QString coreWorkDir() const;         /* 当前内核的工作/配置目录 */
    QString coreConfigPath() const;
    void ensureDirs();
    void saveSettings();
    QString listenAddress() const;
    int     listenPort() const;          /* SOCKS（兼容旧代码） */
    int     listenSocksPort() const;     /* 非法返回 -1 */
    int     listenHttpPort() const;
    void startCoreDownload();
    void setCoreMessage(const QString& msg);
    void setUpdateBusy(bool busy, const QString& msg);
    void setCoreDownloadBusy(bool busy);
    void loadSubMeta();
    void saveSubMeta();
    void loadNodes();
    bool saveNodes();
    QString nodeId(const V2Node& n) const;
    int  indexByNodeId(const QString& id) const;
    void removeNodesBySource(const QString& src);
    void pruneSubNodesForUpdate(const QString& src);
    void ensureFavTable();
    int  favRowByNodeId(const QString& nodeId) const;
    void addFavRow(int nodeIdx);
    void updateFavRowByNodeId(const QString& nodeId);
    void removeFavRowByNodeId(const QString& nodeId);
    int  favNodeIndex(int row) const;
    void startCoreAtIndex(int idx);
    QString geoAssetDir() const;
    void startTrafficPoll();
    void stopTrafficPoll();
    void resetTrafficCounters();
    void refreshTrafficLabel();
    bool nodeSupportedByCore(const V2Node& n) const;
    bool nodeSupportedByCore(const V2Node& n, CoreKind kind) const;
    void recomputeSupport();
    void loadCoreSettings();
    void saveCoreSettings();
    void detectSystemXray();
    void refreshCoreCombo();
    int  xraySystemVersionOk() const;    /* >=1.8 返回 1，过低 0，未知 -1 */
    QString coreDisplayName() const;
    void applyCountryFromName(V2Node& n) const;
    QString countryNameOf(const QString& cc) const;
    void startGeoLookup(bool all);
    void startGeoLookupFor(const V2IndexList& idxs);
    void geoipDatProbe();                       /* 启动只探测 geoip.dat 是否存在（不解析） */
    bool geoipDatReady();                       /* 首次查询时才加载（优先读缓存） */
    bool geoipDatLookup(const QString& ip, QString& cc) const;
    void loadGeoCache();
    void saveGeoCache();
    QString findGeoTool() const;
    void appendNodeDedup(const V2Node& n);
    void startTestBatch(bool real, bool all);
    void startTestBatchFor(bool real, const V2IndexList& idxs);
    void startNextTest();
    void noteTestResult(bool ok);
    void updateTestStatus();
    void finishTest();
    int  pickFreePort();
    void startRealTest(int idx);
    bool buildTestConfig(const V2Node& n, int port, QString& cfg);
    void loadSubscriptions();
    void saveSubscriptions();
    void saveSubLast(const QString& content);
    void appendLog(const QString& msg);
    void appendLogWithPrefix(const QString& prefix, const QString& msg);
    void ensureSubTable();
    int  subRowByUrl(const QString& url) const;
    void addSubRow(const QString& url);
    void updateSubRow(const QString& url);
    void removeSubRow(const QString& url);
    void ensureNodeTable();
    V2IndexList buildNodeView() const;
    int  nodeRowByNodeId(const QString& nodeId) const;
    void setNodeRow(int row, int nodeIdx);
    void syncNodeViewIncremental();
    void syncFavTable();
    void buildNodeTestView(const V2Node& n, QString& tcp, QString& real,
                           QString& st, QString& geoText, int& avail) const;
    void updateNodeTestRow(const QString& nodeId);
    bool coreInstalled() const;
    bool hasGeoFiles() const;
    QString maybeDecodeBase64(const QString& in);
    void parseSubscription(const QString& content, const QString& src);
    void parseVmess(const QString& line, V2Node& node, bool& ok, QString& err);
    void parseVlessTrojan(const QString& line, V2Node& node, bool& ok, QString& err);
    void parseShadowsocks(const QString& line, V2Node& node, bool& ok, QString& err);
    bool generateConfig(const V2Node& node, QString& err);
    int  selectedNodeIndex();
    int  selectedSubIndex();
    void clearNodes();
    void startSubFetch(const QString& url);
    void updateAllSubscriptions();
    void startNextLatency();

    QStringList subs;          /* 订阅 URL 列表 */
    V2NodeList nodes;

    QProcess34* subProc;
    QProcess34* dlProc;
    QProcess34* unzipProc;
    QProcess34* coreProc;
    QProcess34* latProc;
    QProcess34* testCoreProc;    /* 真连接测试临时核心 */
    QProcess34* testCurlProc;    /* 真连接测试 curl */
    QByteArray subData;
    QByteArray dlErrData;      /* 核心下载 stderr（进度/错误） */
    QByteArray latErrData;     /* 延迟测试 stderr（curl -v trace） */
    bool coreDlBusy;
    bool latBusy;
    bool latGotConnected;
    int  curLatIndex;
    V2IntList testQueue;
    bool testIsReal;
    bool testCancel;
    int  testDone;
    int  testTotal;
    int  testOk;
    int  testFail;
    int  testCoreWaitTries;   /* 临时核心就绪轮询计数（100ms/次） */
    int  testPort;             /* 真连接测试临时 SOCKS 端口 */
    QString testUrl;           /* 默认 https://www.gstatic.com/generate_204 */
    QTime latTime;

    QLineEdit* subEdit;
    V2Table* subList;
    V2Table* nodeList;
    QPushButton* testTcpSelBtn;
    QPushButton* testRealSelBtn;
    QPushButton* testTcpAllBtn;
    QPushButton* testRealAllBtn;
    QPushButton* testStopBtn;
    QLabel* coreState;
    QLabel* coreTestSocksIcon;   /* 测试结果：SOCKS 图标/文字 */
    QLabel* coreTestSocksText;
    QLabel* coreTestHttpIcon;
    QLabel* coreTestHttpText;
    QLabel* coreTestMsg;
    QLabel* coreTestTime;        /* 行尾唯一时间标签 */
    /* 最近测试结果持久化（时间单独存，文本保持原始文案） */
    QString lastTestSocks, lastTestHttp, lastTestMsg;
    QString lastTestTime;        /* 上次测试完成时间（整行唯一） */
    int     lastTestSocksKind, lastTestHttpKind;
    QString probeStamp;          /* 本次测试的唯一时间戳 */
    int     probeSocksKind;      /* gstatic 阶段0的 SOCKS 图标 kind */
    QLabel* activeNodeLabel;     /* 当前使用的节点 */
    QTextEdit* log;
    QLabel* logCntLabel;
    QLabel* logSizeLabel;
    QComboBox* logLevelBox;
    QLineEdit* logFilterEdit;
    QStringList logLines;        /* 全量日志行（含时间戳前缀） */
    V2IndexList logLevels;       /* 与 logLines 平行：0=普通 1=警告 2=错误 */
    int logFilterLevel;          /* 0=全部 1=警告 2=错误 */
    long long logTotalBytes;
    QPushButton* startBtn;
    QPushButton* stopBtn;
    QCheckBox* bypassCnCheck;
    QCheckBox* bypassLanCheck;
    QComboBox* listenAddrBox;
    QLineEdit* listenPortEdit;
    QLineEdit* listenSocksEdit;
    QLineEdit* listenHttpEdit;
    QPushButton* updBtn;
    QPushButton* updAllBtn;
    QLabel* nodeStatus;
    QPushButton* coreDlBtn;
    QComboBox* coreSelBox;
    QPushButton* redetectBtn;
    QProcess34* detectProc;
    QByteArray detectData;

    /* 内核选择（持久化） */
    CoreKind coreKind;
    bool     coreSourceSystem;   /* 仅 Xray 有效：使用系统 xray */
    QString  systemXrayPath;
    QString  systemXrayVersion;
    int      dlCoreKind;         /* 下载目标：0=v2ray 1=xray */

    /* 国家查询（离线 geoiplookup 队列） */
    QProcess34* geoProc;
    QByteArray geoData;
    V2IntList geoQueue;
    bool geoBusy;
    int geoCurIdx;
    bool geoToolOk;
    QString geoToolPath;
    QMap<QString, QString> geoCache;   /* ip -> "CC|中文名" */

    /* 端口/连通性测试（curl） */
    QProcess34* probeProc;
    int       probeMode;       /* 0=端口 1=gstatic */
    int       probeStage;      /* 0=SOCKS 1=HTTP */
    QString   probeSocksRes;
    QString   probeHttpRes;

    /* 订阅自动更新（串行队列） */
    QTimer* autoUpdateTimer;
    int autoUpdateIntervalMin;
    QStringList pendingSubUrls;
    int pendingSubIndex;
    bool updatingAll;
    QCheckBox* autoUpdateChk;
    QComboBox* autoUpdateFreqBox;
    bool autoUpdateEnabled;

    /* 实时流量（stats api 轮询 + access.log 请求数） */
    QLabel* trafficLabel;
    QTimer* trafficTimer;
    QTimer* coreStateTimer;      /* 1s 状态同步：进程状态变化即刷新界面（信号之外的兜底）
                                  * 兼修 Qt4 下 start() 后短暂 Starting 导致的状态不刷新 */
    QProcess34* statsProc;
    int apiPort;
    long long trafficUpBase, trafficDownBase;
    long long trafficUpLast, trafficDownLast;
    long long trafficUpRate, trafficDownRate;
    long long reqCountLast;
    long long reqCountOffset;      /* access.log 已扫描到的字节位置（增量计数） */
    /* 跨会话累计流量（settings 持久化：core/totalUp / core/totalDown） */
    long long totalUpBase, totalDownBase;   /* 本次会话起点的累计基线 */
    long long totalUp, totalDown;           /* 基线 + 本次会话实时值 */
    int       totalFlushTick;               /* 每 30s 落盘一次 */

    /* 收藏页 */
    V2Table* favList;

    /* 节点页视图过滤/排序（不动 nodes 主数据） */
    QLineEdit* nodeFilterEdit;
    QComboBox* nodeSortBox;
    V2IndexList nodeViewIdx;

    /* 核心下载进度（百分比，-1 = 未知） */
    int dlProgressPct;
    int dlTry;              /* C：下载尝试 0=gh-proxy，1=直连 GitHub */
    QString dlZipName;      /* C：按架构选择的包名 */

    bool coreStopRequested; /* 区分手动停止 / 异常退出 */
    bool coreStartSignaled; /* 是否已收到 started 信号（用于兜底判断） */
    bool coreRunningKnown;  /* 上一次已知的核心运行状态（状态同步用） */
    bool coreStartPending;  /* 已请求启动、尚未确认运行（连续未运行 → 判失败） */
    bool coreRestartPending;/* 运行中/退出中切换节点：旧核心退出后自动启动目标节点 */
    int  coreRestartNodeIdx;/* coreRestartPending 对应的目标节点索引 */
    bool testCoreAdvancePending; /* 临时核心退出后需要推进下一个节点 */
    int  coreFailTicks;     /* 连续未运行周期计数（1s/次） */
    bool appQuitting;       /* 退出中：不覆盖 runningLast，便于下次恢复 */
    QString curSubUrl;      /* 当前更新中的订阅（写 sub_meta 用） */
    QMap<QString, QString> subMeta;  /* url -> "hh:mm:ss|节点数" */
};

#endif
