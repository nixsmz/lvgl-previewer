#pragma once

#include <QMouseEvent>
#include <QPixmap>
#include <QTimer>
#include <QImage>
#include <QLabel>

#include "lvgl.h"

constexpr int DISP_HOR_RES = 480;
constexpr int DISP_VER_RES = 320;

class QLVGLWidget : public QLabel {

public:
	QLVGLWidget(QSize size, QWidget* parent = nullptr);

	void enableFlush(void);
	void disableFlush(void);
	void enableTouch(void);
	void disableTouch(void);

protected:
	void mousePressEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	void mouseReleaseEvent(QMouseEvent* event) override;

private:
	QTimer timer;
	QImage img;

	uint8_t* buffer;
	lv_display_t* display_driver;
	lv_indev_t* touch_driver;
	volatile uint8_t display_flush;
	volatile uint8_t touch_enable;
	volatile lv_indev_data_t mouse;

	void flush(const lv_area_t* area, uint8_t* px_map);

	static void flush_cb(lv_display_t* disp_drv, const lv_area_t* area, uint8_t* px_map);
	static void touch_read(lv_indev_t* indev, lv_indev_data_t* data);
};
