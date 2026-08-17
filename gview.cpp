#include "gview.h"


gview::gview(QWidget *parent) 
    : QGraphicsView(parent) 
{
    scene = new QGraphicsScene(this);
    setScene(scene);
    
    // ビュー設定（アンチエイリアス有効化、Y軸を上向き（北を上）にするため反転）
    setRenderHint(QPainter::Antialiasing);
    scale(1, -1); // グラフィック view の Y軸を上向き反転（数学・地図座標系に合わせる）
    
    // 描画アイテムの生成
    pathItem = scene->addPath(QPainterPath(), QPen(Qt::blue, 2)); // 過去の軌跡
    currentPosItem = scene->addEllipse(-5, -5, 10, 10, QPen(Qt::red), QBrush(Qt::red)); // 最新位置（直径10m相当）
    currentPosItem->setZValue(1); // 最前面に表示
}

void gview::setOrigin(double lat, double lon) 
{
    originLat = lat;
    originLon = lon;
    hasOrigin = true;
}

void gview::addGpsPoint(double lat, double lon) 
{
    if (!hasOrigin) {
        setOrigin(lat, lon);
    }
    
    // WGS84 から ローカルメートル座標 (x: 東, y: 北) に変換
    QPointF meterPos = wgs84ToMeters(lat, lon);
    trajectoryMeters.append(meterPos);
    
    updateGraphics();
}

QPointF gview::wgs84ToMeters(double lat, double lon) const 
{
    const double metersPerDegLat = 111111.0;
    double dy = (lat - originLat) * metersPerDegLat;
    
    double avgLatRad = ((lat + originLat) / 2.0) * M_PI / 180.0;
    double dx = (lon - originLon) * (metersPerDegLat * std::cos(avgLatRad));
    
    return QPointF(dx, dy); // x: 東方向(m), y: 北方向(m)
}

void gview::updateGraphics() 
{
    if (trajectoryMeters.isEmpty()) return;
    
    // 1. 軌跡パッチの更新
    QPainterPath path;
    path.moveTo(trajectoryMeters.first());
    for (int i = 1; i < trajectoryMeters.size(); ++i) {
        path.lineTo(trajectoryMeters[i]);
    }
    pathItem->setPath(path);
    
    // 2. 最新位置の描画更新
    QPointF latestPos = trajectoryMeters.last();
    currentPosItem->setPos(latestPos);
    
    // 3. 画面範囲（fitRect）の計算：最新位置を中心に全点が収まる領域を算出
    double maxDx = 10.0; // 最小表示幅の保証（半径10m）
    double maxDy = 10.0;
    
    for (const QPointF &pt : trajectoryMeters) {
        maxDx = std::max(maxDx, std::abs(pt.x() - latestPos.x()));
        maxDy = std::max(maxDy, std::abs(pt.y() - latestPos.y()));
    }
    
    // マージン（20%の余白）を持たせた幅と高さ
    double viewWidth = maxDx * 2.0 * 1.2;
    double viewHeight = maxDy * 2.0 * 1.2;
    
    // 最新位置を中心とした矩形を定義
    QRectF fitRect(
                latestPos.x() - viewWidth / 2.0,
                latestPos.y() - viewHeight / 2.0,
                viewWidth,
                viewHeight
                );
    
    // 4. アスペクト比を維持してビューをフィット（最新位置が自動的に画面中心になる）
    fitInView(fitRect, Qt::KeepAspectRatio);
}

void gview::resizeEvent(QResizeEvent *event) 
{
    QGraphicsView::resizeEvent(event);
    updateGraphics();
}
