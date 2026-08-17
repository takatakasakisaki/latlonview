#ifndef GVIEW
#define GVIEW

#include <QGraphicsView>
#include <QObject>
#include <QWidget>

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPathItem>
#include <QGraphicsEllipseItem>
#include <QVector2D>
#include <QList>
#include <cmath>
#include <algorithm>

class gview : public QGraphicsView {
    Q_OBJECT

public:
    gview(QWidget *parent = nullptr);

    // 基準点（原点）の緯度経度を設定
    void setOrigin(double lat, double lon);

    // WGS84 (緯度・経度) データを追加
    void addGpsPoint(double lat, double lon);

private:
    QGraphicsScene *scene;
    QGraphicsPathItem *pathItem;
    QGraphicsEllipseItem *currentPosItem;

    QList<QPointF> trajectoryMeters;
    double originLat = 0.0;
    double originLon = 0.0;
    bool hasOrigin = false;

    // 緯度経度を基準点からのメートル座標(x, y)に変換する近似計算
    QPointF wgs84ToMeters(double lat, double lon) const;

    void updateGraphics();

protected:
    // リサイズ時にも縮尺と中心を再維持
    void resizeEvent(QResizeEvent *event) override;
};

#endif // GVIEW
