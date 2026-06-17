#include <errno.h>
#include <fcntl.h>
#include <getopt.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

#include <xf86drm.h>
#include <xf86drmMode.h>

struct options {
    const char *card;
    const char *connector_name;
    int seconds;
};

struct dumb_buffer {
    uint32_t handle;
    uint32_t pitch;
    uint64_t size;
    uint32_t fb_id;
    void *map;
};

static void usage(const char *argv0) {
    fprintf(stderr,
            "Usage: %s [--card /dev/dri/card0] [--connector eDP-1] [--seconds 5]\n",
            argv0);
}

static const char *connector_type_name(uint32_t type) {
    switch (type) {
    case DRM_MODE_CONNECTOR_VGA:
        return "VGA";
    case DRM_MODE_CONNECTOR_DVII:
        return "DVI-I";
    case DRM_MODE_CONNECTOR_DVID:
        return "DVI-D";
    case DRM_MODE_CONNECTOR_DVIA:
        return "DVI-A";
    case DRM_MODE_CONNECTOR_Composite:
        return "Composite";
    case DRM_MODE_CONNECTOR_SVIDEO:
        return "SVIDEO";
    case DRM_MODE_CONNECTOR_LVDS:
        return "LVDS";
    case DRM_MODE_CONNECTOR_Component:
        return "Component";
    case DRM_MODE_CONNECTOR_9PinDIN:
        return "DIN";
    case DRM_MODE_CONNECTOR_DisplayPort:
        return "DP";
    case DRM_MODE_CONNECTOR_HDMIA:
        return "HDMI-A";
    case DRM_MODE_CONNECTOR_HDMIB:
        return "HDMI-B";
    case DRM_MODE_CONNECTOR_TV:
        return "TV";
    case DRM_MODE_CONNECTOR_eDP:
        return "eDP";
    case DRM_MODE_CONNECTOR_VIRTUAL:
        return "Virtual";
    case DRM_MODE_CONNECTOR_DSI:
        return "DSI";
    default:
        return "Unknown";
    }
}

static void connector_name(char *buf, size_t buflen, drmModeConnector *conn) {
    snprintf(buf, buflen, "%s-%u", connector_type_name(conn->connector_type),
             conn->connector_type_id);
}

static int parse_args(int argc, char **argv, struct options *opts) {
    static const struct option long_options[] = {
        {"card", required_argument, NULL, 'c'},
        {"connector", required_argument, NULL, 'n'},
        {"seconds", required_argument, NULL, 's'},
        {"help", no_argument, NULL, 'h'},
        {0, 0, 0, 0},
    };

    opts->card = "/dev/dri/card0";
    opts->connector_name = NULL;
    opts->seconds = 5;

    for (;;) {
        int ch = getopt_long(argc, argv, "c:n:s:h", long_options, NULL);
        if (ch == -1)
            break;
        switch (ch) {
        case 'c':
            opts->card = optarg;
            break;
        case 'n':
            opts->connector_name = optarg;
            break;
        case 's':
            opts->seconds = atoi(optarg);
            if (opts->seconds < 1)
                opts->seconds = 1;
            break;
        case 'h':
            usage(argv[0]);
            return 1;
        default:
            usage(argv[0]);
            return -1;
        }
    }
    return 0;
}

static drmModeConnector *find_connector(int fd, drmModeRes *res,
                                        const char *wanted_name) {
    for (int i = 0; i < res->count_connectors; i++) {
        drmModeConnector *conn = drmModeGetConnector(fd, res->connectors[i]);
        if (!conn)
            continue;

        char name[64];
        connector_name(name, sizeof(name), conn);
        int usable = conn->connection == DRM_MODE_CONNECTED && conn->count_modes > 0;
        int name_match = !wanted_name || strcmp(name, wanted_name) == 0;

        if (usable && name_match) {
            printf("Using connector %s (%u), mode %s %ux%u\n", name,
                   conn->connector_id, conn->modes[0].name, conn->modes[0].hdisplay,
                   conn->modes[0].vdisplay);
            return conn;
        }
        drmModeFreeConnector(conn);
    }
    return NULL;
}

static drmModeEncoder *find_encoder(int fd, drmModeConnector *conn) {
    if (conn->encoder_id) {
        drmModeEncoder *enc = drmModeGetEncoder(fd, conn->encoder_id);
        if (enc)
            return enc;
    }
    for (int i = 0; i < conn->count_encoders; i++) {
        drmModeEncoder *enc = drmModeGetEncoder(fd, conn->encoders[i]);
        if (enc)
            return enc;
    }
    return NULL;
}

static int create_buffer(int fd, uint32_t width, uint32_t height,
                         struct dumb_buffer *buf) {
    struct drm_mode_create_dumb create = {0};
    create.width = width;
    create.height = height;
    create.bpp = 32;

    if (ioctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create) < 0) {
        perror("DRM_IOCTL_MODE_CREATE_DUMB");
        return -1;
    }

    buf->handle = create.handle;
    buf->pitch = create.pitch;
    buf->size = create.size;

    if (drmModeAddFB(fd, width, height, 24, 32, buf->pitch, buf->handle,
                     &buf->fb_id) != 0) {
        perror("drmModeAddFB");
        return -1;
    }

    struct drm_mode_map_dumb map = {0};
    map.handle = buf->handle;
    if (ioctl(fd, DRM_IOCTL_MODE_MAP_DUMB, &map) < 0) {
        perror("DRM_IOCTL_MODE_MAP_DUMB");
        return -1;
    }

    buf->map = mmap(NULL, buf->size, PROT_READ | PROT_WRITE, MAP_SHARED, fd,
                    map.offset);
    if (buf->map == MAP_FAILED) {
        perror("mmap");
        buf->map = NULL;
        return -1;
    }
    return 0;
}

static void destroy_buffer(int fd, struct dumb_buffer *buf) {
    if (buf->map)
        munmap(buf->map, buf->size);
    if (buf->fb_id)
        drmModeRmFB(fd, buf->fb_id);
    if (buf->handle) {
        struct drm_mode_destroy_dumb destroy = {0};
        destroy.handle = buf->handle;
        ioctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy);
    }
}

static void fill_pattern(struct dumb_buffer *buf, uint32_t width, uint32_t height) {
    uint32_t colors[] = {
        0x00ff2d55, 0x00ffcc00, 0x0000c7be, 0x00007aff,
        0x005856d6, 0x00ffffff, 0x00222222, 0x00000000,
    };
    uint8_t *base = buf->map;
    for (uint32_t y = 0; y < height; y++) {
        uint32_t *row = (uint32_t *)(base + y * buf->pitch);
        for (uint32_t x = 0; x < width; x++) {
            uint32_t band = (x * 8) / (width ? width : 1);
            uint32_t color = colors[band > 7 ? 7 : band];
            if ((x / 16 + y / 16) % 2 == 0)
                color ^= 0x00101010;
            row[x] = color;
        }
    }
}

int main(int argc, char **argv) {
    struct options opts;
    int parsed = parse_args(argc, argv, &opts);
    if (parsed > 0)
        return 0;
    if (parsed < 0)
        return 2;

    int fd = open(opts.card, O_RDWR | O_CLOEXEC);
    if (fd < 0) {
        perror(opts.card);
        return 1;
    }

    drmModeRes *res = drmModeGetResources(fd);
    if (!res) {
        perror("drmModeGetResources");
        close(fd);
        return 1;
    }

    drmModeConnector *conn = find_connector(fd, res, opts.connector_name);
    if (!conn) {
        fprintf(stderr, "No connected connector found");
        if (opts.connector_name)
            fprintf(stderr, " matching %s", opts.connector_name);
        fprintf(stderr, ".\n");
        drmModeFreeResources(res);
        close(fd);
        return 1;
    }

    drmModeEncoder *enc = find_encoder(fd, conn);
    if (!enc) {
        fprintf(stderr, "No encoder found for connector.\n");
        drmModeFreeConnector(conn);
        drmModeFreeResources(res);
        close(fd);
        return 1;
    }

    drmModeModeInfo mode = conn->modes[0];
    drmModeCrtc *old_crtc = drmModeGetCrtc(fd, enc->crtc_id);
    struct dumb_buffer buf = {0};

    if (create_buffer(fd, mode.hdisplay, mode.vdisplay, &buf) != 0) {
        drmModeFreeCrtc(old_crtc);
        drmModeFreeEncoder(enc);
        drmModeFreeConnector(conn);
        drmModeFreeResources(res);
        close(fd);
        return 1;
    }

    fill_pattern(&buf, mode.hdisplay, mode.vdisplay);

    if (drmModeSetCrtc(fd, enc->crtc_id, buf.fb_id, 0, 0, &conn->connector_id, 1,
                       &mode) != 0) {
        perror("drmModeSetCrtc");
        destroy_buffer(fd, &buf);
        drmModeFreeCrtc(old_crtc);
        drmModeFreeEncoder(enc);
        drmModeFreeConnector(conn);
        drmModeFreeResources(res);
        close(fd);
        return 1;
    }

    sleep((unsigned int)opts.seconds);

    if (old_crtc) {
        drmModeSetCrtc(fd, old_crtc->crtc_id, old_crtc->buffer_id, old_crtc->x,
                       old_crtc->y, &conn->connector_id, 1, &old_crtc->mode);
    }

    destroy_buffer(fd, &buf);
    drmModeFreeCrtc(old_crtc);
    drmModeFreeEncoder(enc);
    drmModeFreeConnector(conn);
    drmModeFreeResources(res);
    close(fd);
    return 0;
}

