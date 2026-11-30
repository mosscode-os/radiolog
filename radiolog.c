/*
 * Radio log: the state of the radio and the last messages of all chats and
 * channels on one page. Shows how an app reads the OS mesh node: it polls
 * mc_mesh_info() and redraws only when something changed (every change
 * costs an E-paper refresh).
 */
#include "mosscode.h"

enum { LINES = 8, POLL_MS = 2000 };

static mc_ui_id_t s_radio, s_node, s_advert, s_lines[LINES];
static uint32_t s_newest = 0xFFFFFFFFu, s_rx = 0xFFFFFFFFu, s_contacts = 0xFFFFFFFFu;
static mc_mesh_message_t s_msg; /* too big for the 8 KiB stack many times over */
static char s_buf[MC_MESH_TEXT_MAX + 96];

static void cat(const char *s)
{
    mc_strlcat(s_buf, s, sizeof(s_buf));
}

/* "869,618 MHz · SF8 · 17 empfangen, 3 gesendet · zuletzt -70 dBm" */
static void show_radio(const mc_radio_t *r)
{
    if (!r->ready) {
        s_buf[0] = '\0';
        cat(mc_tr("off"));
    } else {
        char mhz[12], khz[12], sf[12], rx[12], tx[12], rssi[12];
        mc_itoa((int32_t)(r->freq_khz % 1000 + 1000), khz); /* "1618": keeps the leading zeros */
        mc_text_fmt(s_buf, sizeof(s_buf), mc_tr(r->rx ? "radio.rssi" : "radio"),
                    mc_itoa((int32_t)(r->freq_khz / 1000), mhz), khz + 1, mc_itoa(r->sf, sf),
                    mc_itoa((int32_t)r->rx, rx), mc_itoa((int32_t)r->tx, tx), mc_itoa(r->last_rssi, rssi));
    }
    mc_ui_set_text(s_radio, s_buf);
}

/* "[Öffentlich] Echo: hallo" / "[Anna] Ich: hallo · zugestellt" */
static void format_message(const mc_mesh_message_t *m)
{
    s_buf[0] = '\0';
    cat("[");
    if (m->channel == MC_MESH_DIRECT) {
        cat(m->peer);
    } else if (m->channel == 0) {
        cat(mc_tr("public"));
    } else {
        mc_mesh_channel_t ch;
        cat(mc_mesh_channel(m->channel, &ch) == MC_OK ? ch.name : mc_tr("removed"));
    }
    cat("] ");
    if (m->state == MC_MESH_IN) {
        cat(m->channel == MC_MESH_DIRECT ? "" : m->peer);
        cat(m->channel == MC_MESH_DIRECT ? "" : ": ");
    } else {
        cat(mc_tr("me"));
    }
    cat(m->text);
    if (m->channel == MC_MESH_DIRECT && m->state == MC_MESH_DELIVERED) {
        cat(mc_tr("delivered"));
    } else if (m->state == MC_MESH_FAILED) {
        cat(mc_tr("failed"));
    }
}

static void refresh(bool force)
{
    mc_radio_t r;
    if (mc_radio_get(&r) == MC_OK && (force || r.rx != s_rx)) {
        s_rx = r.rx;
        show_radio(&r);
    }
    mc_mesh_info_t info;
    if (mc_mesh_info(&info) != MC_OK) {
        mc_ui_set_text(s_node, mc_tr("nomesh"));
        return;
    }
    if (force || info.contacts != s_contacts) {
        s_contacts = info.contacts;
        s_buf[0] = '\0';
        char num[12];
        mc_text_fmt(s_buf, sizeof(s_buf), mc_tr(info.contacts == 1 ? "node.one" : "node.many"), info.name,
                    mc_itoa((int32_t)info.contacts, num));
        mc_ui_set_text(s_node, info.ready ? s_buf : mc_tr("nomeshrun"));
    }
    if (!force && info.newest == s_newest) {
        return;
    }
    s_newest = info.newest;
    for (uint32_t i = 0; i < LINES; i++) {
        if (mc_mesh_message(i, &s_msg) == MC_OK) {
            format_message(&s_msg);
            mc_ui_set_text(s_lines[i], s_buf);
        } else {
            mc_ui_set_text(s_lines[i], i == 0 ? mc_tr("nomsg") : "");
        }
    }
}

MC_APP_MAIN
{
    mc_err_t err = mc_ui_add(MC_UI_ROOT, MC_UI_HEADING, mc_tr("title"), 0);
    if (err != MC_OK) {
        return err == MC_ERR_NOT_SUPPORTED ? MC_OK : err;
    }
    mc_ui_add(MC_UI_ROOT, MC_UI_TEXT, "", &s_radio);
    mc_ui_add(MC_UI_ROOT, MC_UI_TEXT, "", &s_node);
    mc_ui_add(MC_UI_ROOT, MC_UI_BUTTON, mc_tr("advert"), &s_advert);
    mc_ui_add(MC_UI_ROOT, MC_UI_HEADING, mc_tr("latest"), 0);
    for (int i = 0; i < LINES; i++) {
        mc_ui_add(MC_UI_ROOT, MC_UI_TEXT, "", &s_lines[i]);
    }
    refresh(true);

    for (;;) {
        mc_ui_event_t ev;
        err = mc_ui_next_event(&ev, POLL_MS);
        if (err == MC_ERR_TIMEOUT) {
            refresh(false);
            continue;
        }
        if (err != MC_OK || ev.kind == MC_UI_EV_QUIT) {
            return MC_OK;
        }
        if (ev.kind == MC_UI_EV_CLICK && ev.id == s_advert) {
            mc_ui_set_text(s_advert, mc_mesh_advert() == MC_OK ? mc_tr("advert.ok") : mc_tr("advert.fail"));
        } else if (ev.kind == MC_UI_EV_FOREGROUND) {
            refresh(true);
        }
    }
}
