#include "./driver.hpp"

#define BYTE_PER_PIXEL (LV_COLOR_FORMAT_GET_SIZE(LV_COLOR_FORMAT_RGB888))

QLVGLWidget::QLVGLWidget(QSize size, QWidget* parent) :
    QLabel(parent), timer(this), img(size, QImage::Format_BGR888), mouse{0} {

    // Image buffer
    const uint32_t total = size.width() * size.height() * BYTE_PER_PIXEL;
    buffer = new uint8_t[total];
    std::memset(img.bits(), 0, total);
    setPixmap(QPixmap::fromImage(img));

    // Display driver configuration
    display_driver = lv_display_create(DISP_HOR_RES, DISP_VER_RES);
    lv_display_set_flush_cb(display_driver, flush_cb);
    lv_display_set_user_data(display_driver, this);
    lv_display_set_buffers(display_driver, buffer, NULL, total, LV_DISPLAY_RENDER_MODE_PARTIAL);
    display_flush = 1;

    // Touch driver configuration
    touch_driver = lv_indev_create();
    lv_indev_set_type(touch_driver, LV_INDEV_TYPE_POINTER);
    lv_indev_set_user_data(touch_driver, this);
    lv_indev_set_read_cb(touch_driver, touch_read);
    touch_enable = 1;
     
    // Callback routine
    connect(&timer, &QTimer::timeout, this, [&]() {
        lv_tick_inc(10);
        lv_timer_handler();
    });
    timer.start(10);
}

// Driver display flushing functions
void QLVGLWidget::flush(const lv_area_t* area, uint8_t* px_map) {
    if (!display_flush) return;
    for (uint32_t y = area->y1, z = 0; y <= area->y2; y++) {
        for (uint32_t x = area->x1; x <= area->x2; x++, z += BYTE_PER_PIXEL) {
            uint32_t pixel = y * DISP_HOR_RES + x;
            memcpy(&(img.bits()[pixel * BYTE_PER_PIXEL]), &(px_map[z]), BYTE_PER_PIXEL);
        }
    }
    setPixmap(QPixmap::fromImage(img));
}
void QLVGLWidget::flush_cb(lv_display_t* disp_drv, const lv_area_t* area, uint8_t* px_map) {
    auto* self = static_cast<QLVGLWidget*>(lv_display_get_user_data(disp_drv));
    if (self) self->flush(area, px_map);
    lv_display_flush_ready(disp_drv);
}

// Driver touch event functions
void QLVGLWidget::touch_read(lv_indev_t* indev, lv_indev_data_t* data) {
    auto* self = static_cast<QLVGLWidget*>(lv_indev_get_user_data(indev));
    if (!self) return;
    data->point.x = self->mouse.point.x;
    data->point.y = self->mouse.point.y;
    data->state = self->mouse.state;
}

// Driver mouse event functions
void QLVGLWidget::mousePressEvent(QMouseEvent* event) {
    QPoint position = event->pos();
    mouse.point.x = position.x();
    mouse.point.y = position.y();
    mouse.state = LV_INDEV_STATE_PRESSED;
}
void QLVGLWidget::mouseMoveEvent(QMouseEvent* event) {
    QPoint position = event->pos();
    mouse.point.x = position.x();
    mouse.point.y = position.y();
    mouse.state = LV_INDEV_STATE_PRESSED;
}
void QLVGLWidget::mouseReleaseEvent(QMouseEvent* event) {
    QPoint position = event->pos();
    mouse.point.x = position.x();
    mouse.point.y = position.y();
    mouse.state = LV_INDEV_STATE_RELEASED;
}

// Driver enable/disable display flushing
void QLVGLWidget::enableFlush(void) {
    display_flush = 1;
}
void QLVGLWidget::disableFlush(void) {
    display_flush = 0;
}

// Driver enable disable touch reading
void QLVGLWidget::enableTouch(void) {
    touch_enable = 1;
}
void QLVGLWidget::disableTouch(void) {
    touch_enable = 0;
}
