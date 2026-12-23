/*
 * aPLib compression library  -  the smaller the better :)
 *
 * Reconstructed C89 source for the 32-bit Windows DLL.
 *
 * The original DLL implements all public entry points using the __stdcall
 * calling convention.  Its export table contains both the decorated names
 * (for example _aP_pack@24) and the undecorated aliases (_aP_pack).
 */

#include <stddef.h>

#ifdef AP_STANDALONE
# define AP_CALL __cdecl
#else
# define AP_CALL __stdcall
#endif

#define APLIB_ERROR (-1)

typedef int (AP_CALL *ap_callback)(unsigned int, unsigned int,
                                   unsigned int, void *);

/* --------------------------------------------------------------------- */
/* Tables                                                                */
/* --------------------------------------------------------------------- */

static const unsigned char aP_checksum_data[256] = {
    0x0D, 0x0A, 0x0D, 0x0A, 0x61, 0x50, 0x4C, 0x69, 0x62, 0x20, 0x76, 0x30, 0x2E, 0x34, 0x34, 0x20,
    0x20, 0x2D, 0x20, 0x20, 0x74, 0x68, 0x65, 0x20, 0x73, 0x6D, 0x61, 0x6C, 0x6C, 0x65, 0x72, 0x20,
    0x74, 0x68, 0x65, 0x20, 0x62, 0x65, 0x74, 0x74, 0x65, 0x72, 0x20, 0x3A, 0x29, 0x0D, 0x0A, 0x43,
    0x6F, 0x70, 0x79, 0x72, 0x69, 0x67, 0x68, 0x74, 0x20, 0x28, 0x63, 0x29, 0x20, 0x31, 0x39, 0x39,
    0x38, 0x2D, 0x32, 0x30, 0x30, 0x38, 0x20, 0x62, 0x79, 0x20, 0x4A, 0x6F, 0x65, 0x72, 0x67, 0x65,
    0x6E, 0x20, 0x49, 0x62, 0x73, 0x65, 0x6E, 0x2C, 0x20, 0x41, 0x6C, 0x6C, 0x20, 0x52, 0x69, 0x67,
    0x68, 0x74, 0x73, 0x20, 0x52, 0x65, 0x73, 0x65, 0x72, 0x76, 0x65, 0x64, 0x2E, 0x0D, 0x0A, 0x0D,
    0x0A, 0x54, 0x68, 0x69, 0x73, 0x20, 0x63, 0x6F, 0x70, 0x79, 0x20, 0x6F, 0x66, 0x20, 0x61, 0x50,
    0x4C, 0x69, 0x62, 0x20, 0x69, 0x73, 0x20, 0x66, 0x72, 0x65, 0x65, 0x20, 0x66, 0x6F, 0x72, 0x20,
    0x6E, 0x6F, 0x6E, 0x2D, 0x63, 0x6F, 0x6D, 0x6D, 0x65, 0x72, 0x63, 0x69, 0x61, 0x6C, 0x20, 0x75,
    0x73, 0x65, 0x2E, 0x0D, 0x0A, 0x0D, 0x0A, 0x4D, 0x6F, 0x72, 0x65, 0x20, 0x69, 0x6E, 0x66, 0x6F,
    0x72, 0x6D, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x3A, 0x20, 0x68, 0x74, 0x74, 0x70, 0x3A, 0x2F, 0x2F,
    0x77, 0x77, 0x77, 0x2E, 0x69, 0x62, 0x73, 0x65, 0x6E, 0x73, 0x6F, 0x66, 0x74, 0x77, 0x61, 0x72,
    0x65, 0x2E, 0x63, 0x6F, 0x6D, 0x2F, 0x0D, 0x0A, 0x0D, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x55, 0x1B, 0x3C, 0x1F, 0x9E, 0x9B, 0x21, 0x96, 0xD8, 0x53, 0x92, 0x3F, 0xC2, 0x31, 0x75, 0x21,
    0xD5, 0xDE, 0xAA, 0x5D, 0xB8, 0x2A, 0x38, 0x0A, 0xBB, 0xE0, 0xBE, 0xB0, 0x76, 0x05, 0x95, 0xCE
};
static const unsigned int aP_crc_table[256] = {
    0x00000000, 0x77073096, 0xEE0E612C, 0x990951BA, 0x076DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3,
    0x0EDB8832, 0x79DCB8A4, 0xE0D5E91E, 0x97D2D988, 0x09B64C2B, 0x7EB17CBD, 0xE7B82D07, 0x90BF1D91,
    0x1DB71064, 0x6AB020F2, 0xF3B97148, 0x84BE41DE, 0x1ADAD47D, 0x6DDDE4EB, 0xF4D4B551, 0x83D385C7,
    0x136C9856, 0x646BA8C0, 0xFD62F97A, 0x8A65C9EC, 0x14015C4F, 0x63066CD9, 0xFA0F3D63, 0x8D080DF5,
    0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172, 0x3C03E4D1, 0x4B04D447, 0xD20D85FD, 0xA50AB56B,
    0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6, 0xACBCF940, 0x32D86CE3, 0x45DF5C75, 0xDCD60DCF, 0xABD13D59,
    0x26D930AC, 0x51DE003A, 0xC8D75180, 0xBFD06116, 0x21B4F4B5, 0x56B3C423, 0xCFBA9599, 0xB8BDA50F,
    0x2802B89E, 0x5F058808, 0xC60CD9B2, 0xB10BE924, 0x2F6F7C87, 0x58684C11, 0xC1611DAB, 0xB6662D3D,
    0x76DC4190, 0x01DB7106, 0x98D220BC, 0xEFD5102A, 0x71B18589, 0x06B6B51F, 0x9FBFE4A5, 0xE8B8D433,
    0x7807C9A2, 0x0F00F934, 0x9609A88E, 0xE10E9818, 0x7F6A0DBB, 0x086D3D2D, 0x91646C97, 0xE6635C01,
    0x6B6B51F4, 0x1C6C6162, 0x856530D8, 0xF262004E, 0x6C0695ED, 0x1B01A57B, 0x8208F4C1, 0xF50FC457,
    0x65B0D9C6, 0x12B7E950, 0x8BBEB8EA, 0xFCB9887C, 0x62DD1DDF, 0x15DA2D49, 0x8CD37CF3, 0xFBD44C65,
    0x4DB26158, 0x3AB551CE, 0xA3BC0074, 0xD4BB30E2, 0x4ADFA541, 0x3DD895D7, 0xA4D1C46D, 0xD3D6F4FB,
    0x4369E96A, 0x346ED9FC, 0xAD678846, 0xDA60B8D0, 0x44042D73, 0x33031DE5, 0xAA0A4C5F, 0xDD0D7CC9,
    0x5005713C, 0x270241AA, 0xBE0B1010, 0xC90C2086, 0x5768B525, 0x206F85B3, 0xB966D409, 0xCE61E49F,
    0x5EDEF90E, 0x29D9C998, 0xB0D09822, 0xC7D7A8B4, 0x59B33D17, 0x2EB40D81, 0xB7BD5C3B, 0xC0BA6CAD,
    0xEDB88320, 0x9ABFB3B6, 0x03B6E20C, 0x74B1D29A, 0xEAD54739, 0x9DD277AF, 0x04DB2615, 0x73DC1683,
    0xE3630B12, 0x94643B84, 0x0D6D6A3E, 0x7A6A5AA8, 0xE40ECF0B, 0x9309FF9D, 0x0A00AE27, 0x7D079EB1,
    0xF00F9344, 0x8708A3D2, 0x1E01F268, 0x6906C2FE, 0xF762575D, 0x806567CB, 0x196C3671, 0x6E6B06E7,
    0xFED41B76, 0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC, 0xF9B9DF6F, 0x8EBEEFF9, 0x17B7BE43, 0x60B08ED5,
    0xD6D6A3E8, 0xA1D1937E, 0x38D8C2C4, 0x4FDFF252, 0xD1BB67F1, 0xA6BC5767, 0x3FB506DD, 0x48B2364B,
    0xD80D2BDA, 0xAF0A1B4C, 0x36034AF6, 0x41047A60, 0xDF60EFC3, 0xA867DF55, 0x316E8EEF, 0x4669BE79,
    0xCB61B38C, 0xBC66831A, 0x256FD2A0, 0x5268E236, 0xCC0C7795, 0xBB0B4703, 0x220216B9, 0x5505262F,
    0xC5BA3BBE, 0xB2BD0B28, 0x2BB45A92, 0x5CB36A04, 0xC2D7FFA7, 0xB5D0CF31, 0x2CD99E8B, 0x5BDEAE1D,
    0x9B64C2B0, 0xEC63F226, 0x756AA39C, 0x026D930A, 0x9C0906A9, 0xEB0E363F, 0x72076785, 0x05005713,
    0x95BF4A82, 0xE2B87A14, 0x7BB12BAE, 0x0CB61B38, 0x92D28E9B, 0xE5D5BE0D, 0x7CDCEFB7, 0x0BDBDF21,
    0x86D3D2D4, 0xF1D4E242, 0x68DDB3F8, 0x1FDA836E, 0x81BE16CD, 0xF6B9265B, 0x6FB077E1, 0x18B74777,
    0x88085AE6, 0xFF0F6A70, 0x66063BCA, 0x11010B5C, 0x8F659EFF, 0xF862AE69, 0x616BFFD3, 0x166CCF45,
    0xA00AE278, 0xD70DD2EE, 0x4E048354, 0x3903B3C2, 0xA7672661, 0xD06016F7, 0x4969474D, 0x3E6E77DB,
    0xAED16A4A, 0xD9D65ADC, 0x40DF0B66, 0x37D83BF0, 0xA9BCAE53, 0xDEBB9EC5, 0x47B2CF7F, 0x30B5FFE9,
    0xBDBDF21C, 0xCABAC28A, 0x53B39330, 0x24B4A3A6, 0xBAD03605, 0xCDD70693, 0x54DE5729, 0x23D967BF,
    0xB3667A2E, 0xC4614AB8, 0x5D681B02, 0x2A6F2B94, 0xB40BBE37, 0xC30C8EA1, 0x5A05DF1B, 0x2D02EF8D
};

/* --------------------------------------------------------------------- */
/* Small helpers                                                         */
/* --------------------------------------------------------------------- */

typedef struct ap_match {
    unsigned int offset;
    unsigned int length;
} ap_match;

typedef struct ap_state {
    unsigned int *next;
    unsigned int *head[256];
    unsigned int pos;
    const unsigned char *insert_pos;
    unsigned int floor_pos;
    unsigned char *dst;
    const unsigned char *src;
    unsigned char *tag;
    unsigned int bitcount;
    const unsigned char *base_m1;
    unsigned int last_off;
    int mode;
} ap_state;

static void ap_putbit(ap_state *st, int bit)
{
    if (st->bitcount-- == 1u) {
        st->tag = st->dst;
        st->bitcount = 8u;
        st->dst++;
    }
    if (bit) {
        *st->tag = (unsigned char)(*st->tag * 2 + 1);
    } else {
        *st->tag = (unsigned char)(*st->tag * 2);
    }
}

static void ap_putbit0(ap_state *st)
{
    if (st->bitcount-- == 1u) {
        st->tag = st->dst;
        st->bitcount = 8u;
        st->dst++;
    }
    *st->tag = (unsigned char)(*st->tag * 2);
}

static void ap_putbit1(ap_state *st)
{
    if (st->bitcount-- == 1u) {
        st->tag = st->dst;
        st->bitcount = 8u;
        st->dst++;
    }
    *st->tag = (unsigned char)(*st->tag * 2 + 1);
}

static void ap_putgamma(ap_state *st, unsigned int value)
{
    unsigned int v2 = value;
    unsigned int v3 = value;
    int count = 0;

    do {
        unsigned int v5 = v2 & 1u;
        v2 >>= 1;
        ++count;
        v3 = v5 + 2u * v3;
    } while (v2 > 1u);

    --count;
    while (count != 0) {
        ap_putbit(st, (int)(v3 & 1u));
        ap_putbit(st, 1);
        v3 >>= 1;
        --count;
    }
    ap_putbit(st, (int)(v3 & 1u));
    ap_putbit(st, 0);
}

/* Cost returned by the original 0x401000 helper. */
static unsigned int ap_gamma_cost(unsigned int value)
{
    if (value < 2u) {
        return 100u;
    }
    if (value < 4u) return 2u;
    if (value < 8u) return 4u;
    if (value < 16u) return 6u;
    if (value < 32u) return 8u;
    if (value < 64u) return 10u;
    if (value < 128u) return 12u;
    if (value < 256u) return 14u;
    if (value < 512u) return 16u;
    if (value < 1024u) return 18u;
    if (value < 2048u) return 20u;
    if (value < 4096u) return 22u;
    if (value < 0x2000u) return 24u;
    if (value < 0x4000u) return 26u;
    if (value < 0x8000u) return 28u;
    if (value < 0x10000u) return 30u;
    return 32u;
}

static int ap_match_cost(ap_state *st, unsigned int offset,
                         unsigned int length)
{
    unsigned int v3 = length;

    if (offset < 0x80u && length < 4u) {
        if (offset != st->last_off) {
            return (offset != 0u) ? 11 : 5;
        }
        return (int)ap_gamma_cost(length) + 4;
    }
    if (offset == st->last_off) {
        return (int)ap_gamma_cost(length) + 4;
    }
    if (offset >= 0x80u) {
        if (offset >= 0x500u) {
            v3 = length - 1u;
        }
        if (offset >= 0x7D00u) {
            --v3;
        }
    } else {
        v3 = length - 2u;
    }
    return (int)(ap_gamma_cost((offset >> 8) + 3u) +
                 ap_gamma_cost(v3) + 10u);
}

static unsigned int ap_literal_cost(const unsigned char *p,
                                    unsigned int back,
                                    unsigned int count)
{
    unsigned int cost = 0;
    unsigned int width = (back > 15u) ? 15u : back;
    const unsigned char *hist = p - width;

    while (count != 0) {
        unsigned char c = *p;
        if (c == 0) {
            cost += 7u;
        } else {
            unsigned int n = width;
            const unsigned char *q = hist;
            while (n != 0) {
                if (c == *q) {
                    break;
                }
                --n;
                ++q;
            }
            cost += 7u;
            if (n == 0) {
                cost += 2u;
            }
        }
        ++p;
        ++hist;
        --count;
    }
    return cost;
}

static void ap_encode_literal(ap_state *st, const unsigned char *p,
                              unsigned int pos)
{
    unsigned char c = *p;

    st->mode = 0;
    if (c == 0) {
        ap_putbit(st, 1);
        ap_putbit(st, 1);
        ap_putbit(st, 1);
        ap_putbit(st, 0);
        ap_putbit(st, 0);
        ap_putbit(st, 0);
        ap_putbit(st, 0);
        return;
    }

    {
        unsigned int dist = (pos > 15u) ? 15u : pos;
        const unsigned char *q = p - dist;
        while (*q != c) {
            --dist;
            ++q;
            if (dist == 0) {
                ap_putbit(st, 0);
                *st->dst++ = c;
                return;
            }
        }
        if (dist == 0) {
            ap_putbit(st, 0);
            *st->dst++ = c;
            return;
        }
        ap_putbit(st, 1);
        ap_putbit(st, 1);
        ap_putbit(st, 1);
        ap_putbit(st, (dist & 8u) != 0u);
        ap_putbit(st, (dist & 4u) != 0u);
        ap_putbit(st, (dist & 2u) != 0u);
        ap_putbit(st, (dist & 1u) != 0u);
    }
}

static void ap_encode_match(ap_state *st, unsigned int offset,
                            unsigned int length)
{
    if (st->mode != 0) {
        if (offset < 0x80u && length < 4u) {
            ap_putbit(st, 1);
            ap_putbit(st, 1);
            ap_putbit(st, 0);
            *st->dst++ = (unsigned char)((offset << 1) | (length & 1u));
            st->last_off = offset;
            return;
        }
        ap_putbit(st, 1);
        ap_putbit(st, 0);
        ap_putgamma(st, (offset >> 8) + 2u);
        *st->dst++ = (unsigned char)offset;
        st->last_off = offset;
        if (offset < 0x80u) {
            ap_putgamma(st, length - 2u);
            return;
        }
        if (offset >= 0x500u) {
            --length;
        }
        if (offset >= 0x7D00u) {
            --length;
        }
        ap_putgamma(st, length);
        return;
    }

    st->mode = 1;
    if (offset < 0x80u && length < 4u && offset != st->last_off) {
        ap_putbit(st, 1);
        ap_putbit(st, 1);
        ap_putbit(st, 0);
        *st->dst++ = (unsigned char)((offset << 1) | (length & 1u));
        st->last_off = offset;
        return;
    }

    ap_putbit(st, 1);
    ap_putbit(st, 0);
    if (offset == st->last_off) {
        ap_putbit(st, 0);
        ap_putbit(st, 0);
    } else {
        ap_putgamma(st, (offset >> 8) + 3u);
        *st->dst++ = (unsigned char)offset;
        st->last_off = offset;
        if (offset < 0x80u) {
            ap_putgamma(st, length - 2u);
            return;
        }
        if (offset >= 0x500u) {
            --length;
        }
        if (offset >= 0x7D00u) {
            --length;
        }
    }
    ap_putgamma(st, length);
}

/* --------------------------------------------------------------------- */
/* Match finder                                                          */
/* --------------------------------------------------------------------- */

static void ap_find_match(ap_state *st, ap_match *out,
                          const unsigned char *cur,
                          unsigned int max_offset,
                          unsigned int max_length)
{
    unsigned int best_offset = 0;
    unsigned int best_length = 0;
    unsigned int node;
    unsigned int i;
    const unsigned char *cand;

    while (st->insert_pos < cur) {
        unsigned int p = st->pos;
        unsigned int idx;
        unsigned char b0;
        unsigned char b1;

        if (p + 92160u <= p) {
            idx = 0;
        } else if (p <= st->floor_pos) {
            idx = p - st->floor_pos + 92160u;
        } else {
            idx = p - st->floor_pos;
        }

        b0 = *st->insert_pos;
        b1 = st->insert_pos[1];
        st->next[idx] = st->head[b0][b1];
        st->head[b0][b1] = st->pos;

        p = st->pos + 1u;
        ++st->insert_pos;
        st->pos = p;
        if (p - st->floor_pos > 92160u) {
            st->floor_pos = p - 1u;
        }
    }

    if (max_length > 0x16700u) {
        max_length = 0x16700u;
    } else if (max_length <= 1u) {
        out->offset = 0;
        out->length = 0;
        return;
    }

    node = st->head[cur[0]][cur[1]];
    if (node == 0) {
        out->offset = 0;
        out->length = 0;
        return;
    }

    cand = st->base_m1 + node;
    if (max_offset > 0x16700u) {
        max_offset = 0x16700u;
    }

    while (cand >= cur) {
        unsigned int next;
        if (node == 0) {
            break;
        }
        if (node + 92160u <= st->pos) {
            next = 0;
        } else if (node <= st->floor_pos) {
            next = node - st->floor_pos + 92160u;
        } else {
            next = node - st->floor_pos;
        }
        node = st->next[next];
        cand = st->base_m1 + node;
    }

    if (node == 0) {
        out->offset = 0;
        out->length = 0;
        return;
    }

    for (i = 2048u; node != 0; ) {
        unsigned int offset = (unsigned int)(cur - cand);
        if (offset > max_offset) {
            break;
        }

        if (cand[best_length] == cur[best_length] ||
            offset == st->last_off) {
            unsigned int len = 2u;

            if (max_length > 2u) {
                const unsigned char *a = cur + 2;
                const unsigned char *b = cand + 2;
                while (len < max_length && *a == *b) {
                    ++len;
                    ++a;
                    ++b;
                }
            }

            if (len == max_length) {
                best_offset = offset;
                best_length = len;
                break;
            }

            if (len > best_length) {
                int diff = ap_match_cost(st, offset, len) -
                           ap_match_cost(st, best_offset, best_length);
                if ((int)len > (int)best_length + (2 * diff) / 13) {
                    best_offset = offset;
                    best_length = len;
                    goto next_node;
                }
            }

            if (offset == st->last_off) {
                int diff = ap_match_cost(st, best_offset, best_length) -
                           ap_match_cost(st, offset, len);
                if ((int)len + diff / 6 >= (int)best_length) {
                    best_offset = offset;
                    best_length = len;
                }
            }
        }

next_node:
        {
            unsigned int next;
            if (node + 92160u <= st->pos) {
                next = 0;
            } else if (node <= st->floor_pos) {
                next = node - st->floor_pos + 92160u;
            } else {
                next = node - st->floor_pos;
            }
            node = st->next[next];
            cand = st->base_m1 + node;
        }

        --i;
        if (i == 0u || node == 0) {
            break;
        }
    }

    out->offset = best_offset;
    out->length = best_length;
}

/* --------------------------------------------------------------------- */
/* Compressor                                                            */
/* --------------------------------------------------------------------- */

static unsigned int ap_pack_internal(ap_state *st,
                                     const void *source,
                                     void *destination,
                                     unsigned int length,
                                     void *workmem,
                                     ap_callback callback,
                                     void *cbparam)
{
    const unsigned char *a2 = (const unsigned char *)source;
    unsigned char *a3 = (unsigned char *)destination;
    unsigned int cmpsum = 0;
    unsigned int v7 = 0;
    unsigned int v19 = 1;
    unsigned int v93 = 1;
    unsigned int v82 = 0xFFFFFFFFu;
    unsigned int v81 = 0;
    unsigned int v87 = 0;
    unsigned int v88 = 0;
    unsigned int v23 = 0;
    unsigned int v89 = 0;
    unsigned int v90 = 0;
    unsigned int v79 = 0;
    unsigned int v24 = 0;
    unsigned int v25, v26, v27, v28, v29, v32, v33, v34;
    unsigned int v35, v36, v37, v38, v39, v40, v41, v43, v44;
    unsigned int v45, v46, v47, v49, v50, v52, v53, v54;
    unsigned int v55, v56, v57, v58, v59, v60, v61, v62;
    unsigned int v65, v66, v67, v68, v69;
    unsigned int v71;
    const unsigned char *v70;
    const unsigned char *v72;
    const unsigned char *v78 = (const unsigned char *)0;
    unsigned int v80 = 0;
    unsigned int v83 = 0;
    unsigned int v84 = 0;
    unsigned int i, j;
    ap_match m_cur;
    ap_match m_look;
    ap_match m_tmp;

    if (length == 0u) {
        return 0u;
    }
    if (source == (const void *)0 || destination == (void *)0) {
        return (unsigned int)APLIB_ERROR;
    }
    if (workmem == (void *)0) {
        return (unsigned int)APLIB_ERROR;
    }

    st->src = a2;
    st->base_m1 = a2 - 1;
    st->dst = a3;

    cmpsum = 0xDD3BEAABu;
    for (i = 0; i < 256u; i += 4u) {
        cmpsum = (cmpsum << 1) | (cmpsum >> 31);
        cmpsum ^= aP_checksum_data[i];
        cmpsum = (cmpsum << 1) | (cmpsum >> 31);
        cmpsum ^= aP_checksum_data[i + 1u];
        cmpsum = (cmpsum << 1) | (cmpsum >> 31);
        cmpsum ^= aP_checksum_data[i + 2u];
        cmpsum = (cmpsum << 1) | (cmpsum >> 31);
        cmpsum ^= aP_checksum_data[i + 3u];
    }
    if (cmpsum != 0u) {
        return cmpsum;
    }

    st->next = (unsigned int *)workmem;
    {
        unsigned int *base = st->next + 92166u;
        for (i = 0; i < 256u; ++i) {
            st->head[i] = base;
            for (j = 0; j < 256u; ++j) {
                base[j] = 0;
            }
            base += 256u;
        }
    }

    st->insert_pos = st->src;
    st->last_off = 0xFFFFFFFFu;
    st->pos = 1u;
    st->floor_pos = 0u;
    st->next[0] = 0u;
    st->dst = a3;
    st->src = a2;
    st->mode = 0;

    *a3 = *a2;
    st->dst = a3 + 1;
    st->src = a2 + 1;
    st->bitcount = 1u;
    v19 = 1u;
    v93 = 1u;
    v82 = 0xFFFFFFFFu;
    v81 = 0u;
    v78 = (const unsigned char *)0;
    v7 = 0u;

    if (length - 1u > 1u) {
        for (;;) {
            if (callback != (ap_callback)0) {
                ++v81;
                if ((unsigned char)v81 == 0u &&
                    !callback(length,
                              (unsigned int)(st->src - a2),
                              (unsigned int)(st->dst - a3),
                              cbparam)) {
                    goto L_fail;
                }
            }

            if (v19 == v82) {
                v23 = m_look.length;
                v88 = m_look.length;
                v87 = m_look.offset;
            } else {
                ap_find_match(st, &m_cur, st->src, v19, length - v19);
                v87 = m_cur.offset;
                v88 = m_cur.length;
                v23 = v88;
            }

            if (v23 < 2u) {
                if (v7 != 0u) {
                    ++v7;
                } else {
                    ap_encode_literal(st, st->src, v19);
                }
                goto L_111;
            }

            v24 = st->last_off;
            v79 = 0u;
            if (v87 != v24) {
                goto L_32;
            }
            if (v7 > 1u && v89 != v24) {
                break;
            }

L_68:
            if (v7 != 0u) {
                if (v7 <= 1u) {
                    ap_encode_literal(st,
                                      (const unsigned char *)v78,
                                      v19 - 1u);
                } else {
                    v52 = v7 - v19 + length;
                    if (v52 > v7) {
                        v52 = v7;
                    }
                    v53 = v19 - v7;
                    v80 = v53;
                    ap_find_match(st, &m_tmp,
                                  (const unsigned char *)v78,
                                  v53, v52);
                    if (m_tmp.length >= v7) {
                        v54 = ap_match_cost(st, m_tmp.offset, v7);
                        v55 = ap_match_cost(st, v89, v7);
                        v53 = v80;
                        if (v55 > v54) {
                            v89 = m_tmp.offset;
                            v90 = m_tmp.length;
                        }
                    }
                    v56 = ap_literal_cost((const unsigned char *)v78,
                                          v53, v7);
                    if ((unsigned int)ap_match_cost(st, v89, v7) >= v56) {
                        v19 = v93;
                    L_88:
                        do {
                            ap_encode_literal(st,
                                (const unsigned char *)v78,
                                v19 - v7);
                            v78++;
                            v7--;
                        } while (v7 != 0u);
                        goto L_92;
                    }

                    v57 = v87;
                    if (v87 == st->last_off) {
                        v58 = ap_literal_cost((const unsigned char *)v78,
                                              v80, v7);
                        v59 = ap_match_cost(st, v57, v23) + v58;
                        v60 = ap_match_cost(st, v57 + 1u, v23);
                        v19 = v93;
                        v61 = ap_match_cost(st, v89, v7) + v60;
                        v23 = v88;
                        if (v59 <= v61) {
                            goto L_88;
                        }
                    } else {
                        v19 = v93;
                    }

                    if ((v89 != st->last_off || st->mode != 0) &&
                        ((v89 >= 1280u && v7 == 2u) ||
                         (v89 >= 32000u && v7 == 3u))) {
                        goto L_88;
                    }
                    ap_encode_match(st, v89, v7);
                }
                v7 = 0u;
            }

L_92:
            if (v23 <= 3u) {
                v62 = ap_literal_cost(st->src, v19, v23);
                if ((unsigned int)ap_match_cost(st, v87, v23) > v62 ||
                    ((v87 != st->last_off || st->mode != 0) &&
                     ((v87 >= 1280u && v23 == 2u) ||
                      (v87 >= 32000u)))) {
                    if (v23 != 0u) {
                        v84 = v23;
                        do {
                            ap_encode_literal(st, st->src, v93);
                            v35 = (v84 == 1u);
                            st->src++;
                            --v84;
                        } while (!v35);
                    }
                    v19 = v23 + v93 - 1u;
                    goto L_113;
                }
                v19 = v93;
            }

            ap_encode_match(st, v87, v23);
            st->src += v23;
            v19 = v23 + v19 - 1u;
            goto L_112;

L_111:
            st->src += 1;
L_112:
L_113:
            if (v7 != 0u && v7 == v90) {
                v65 = v7 - v19 + length;
                if (v65 > v7) {
                    v65 = v7;
                }
                v66 = v19 - v7;
                ap_find_match(st, &m_tmp,
                              (const unsigned char *)v78,
                              v19 - v7, v65);
                if (m_tmp.length >= v7) {
                    v67 = ap_match_cost(st, m_tmp.offset, v7);
                    v68 = ap_match_cost(st, v89, v7);
                    v66 = v19 - v7;
                    if (v68 > v67) {
                        v89 = m_tmp.offset;
                        v90 = m_tmp.length;
                    }
                }
                v69 = ap_literal_cost((const unsigned char *)v78,
                                      v66, v7);
                if ((unsigned int)ap_match_cost(st, v89, v7) >= v69 ||
                    ((v89 != st->last_off || st->mode != 0) &&
                     ((v89 >= 1280u && v7 == 2u) ||
                      (v89 >= 32000u && v7 == 3u)))) {
                    v70 = v78;
                    do {
                        ap_encode_literal(st,
                            (const unsigned char *)v70,
                            v19 - v7);
                        v70++;
                        v7--;
                    } while (v7 != 0u);
                    v78 = v70;
                } else {
                    ap_encode_match(st, v89, v7);
                    v7 = 0u;
                }
            }

            v93 = ++v19;
            if (v19 >= length - 1u) {
                if (v7 != 0u) {
                    if (v7 <= 1u) {
                        ap_encode_literal(st,
                                          (const unsigned char *)v78,
                                          v19 - 1u);
                    } else {
                        v71 = ap_literal_cost(
                                  (const unsigned char *)v78,
                                  v19 - v7, v7);
                        if ((unsigned int)ap_match_cost(st, v89, v7) > v71 ||
                            ((v89 != st->last_off || st->mode != 0) &&
                             ((v89 >= 1280u && v7 == 2u) ||
                              (v89 >= 32000u && v7 == 3u)))) {
                            v72 = v78;
                            do {
                                ap_encode_literal(st,
                                    (const unsigned char *)v72,
                                    v19 - v7);
                                v72++;
                                v7--;
                            } while (v7 != 0u);
                        } else {
                            ap_encode_match(st, v89, v7);
                        }
                    }
                }
                goto L_147;
            }
        }

        v25 = ap_literal_cost((const unsigned char *)v78,
                              v19 - v7, v7);
        if ((unsigned int)ap_match_cost(st, v89, v7) < v25 &&
            (v89 < 1280u || v7 != 2u) &&
            (v89 < 32000u || v7 != 3u)) {
            v19 = v93;
        L_32:
            v83 = length - v19;
            v26 = v19 + 1u;
            ap_find_match(st, &m_look, st->src + 1, v26, v83 - 1u);
            v82 = v26;

            if (m_look.offset < v87) {
                int cnext = ap_match_cost(st, m_look.offset, m_look.length);
                int ccur = ap_match_cost(st, v87, v23);
                v32 = (unsigned int)cnext;
                v33 = (unsigned int)ccur;
                v34 = (unsigned int)((int)m_look.length + (ccur - cnext) / 4);
                if ((int)v23 < (int)v34) {
                    v79 = 1u;
                }
            } else {
                int cnext = ap_match_cost(st, m_look.offset, m_look.length);
                int ccur = ap_match_cost(st, v87, v23);
                int delta = (2 * (ccur - cnext)) / 9;
                v27 = (unsigned int)cnext;
                v28 = (unsigned int)delta;
                v29 = (unsigned int)((int)m_look.length + delta);
                if ((int)v23 < (int)v29) {
                    v79 = 1u;
                }
            }

            v35 = (v7 == 0u);
            if (v7 != 0u) {
                if (m_look.length >= v23) {
                    v36 = ap_match_cost(st, m_look.offset, m_look.length);
                    if (v36 < (unsigned int)ap_match_cost(st, v87, v23)) {
                        v79 = 1u;
                    }
                }
                v35 = (v7 == 0u);
            }

            if (v35 && m_look.length < v23) {
                v37 = m_look.length;
                v38 = ap_literal_cost(st->src, v93, 1u);
                v39 = v38 + ap_match_cost(st, m_look.offset, v37) + 1u;
                if (v39 > (unsigned int)ap_match_cost(st, v87, v23)) {
                    v79 = 0u;
                } else if (v79) {
                    goto L_105;
                }
            } else if (v79) {
                goto L_105;
            }

            if (v23 > 2u) {
                ap_find_match(st, &m_tmp, st->src + 2, v93 + 2u, v83 - 2u);
                v40 = v87;
                {
                    int delta;
                    int cnext = ap_match_cost(st, m_tmp.offset, m_tmp.length);
                    int ccur = ap_match_cost(st, v40, v23);
                    if (m_tmp.offset < v87) {
                        delta = (2 * (ccur - cnext)) / 11;
                        v43 = (unsigned int)cnext;
                        v44 = (unsigned int)delta;
                    } else {
                        delta = (ccur - cnext) / 4;
                        v41 = (unsigned int)cnext;
                    }
                    if ((int)v23 < (int)m_tmp.length + delta) {
                        v79 = 1u;
                    }
                }
                if (v7 != 0u) {
                    if (m_tmp.length >= v23) {
                        v45 = ap_match_cost(st, m_tmp.offset, m_tmp.length);
                        if (v45 < (unsigned int)ap_match_cost(st, v87, v23)) {
                            goto L_105;
                        }
                    }
                }
                if (v79) {
                    goto L_105;
                }
                if (v23 > 3u) {
                    ap_find_match(st, &m_tmp, st->src + 3,
                                  v93 + 3u, v83 - 3u);
                    v46 = v87;
                    {
                        int delta;
                        int cnext = ap_match_cost(st, m_tmp.offset,
                                                  m_tmp.length);
                        int ccur = ap_match_cost(st, v46, v23);
                        if (m_tmp.offset < v87) {
                            delta = (2 * (ccur - cnext)) / 11;
                            v49 = (unsigned int)cnext;
                            v50 = (unsigned int)delta;
                        } else {
                            delta = (ccur - cnext) / 4;
                            v47 = (unsigned int)cnext;
                        }
                        if ((int)v23 < (int)m_tmp.length + delta) {
                            v79 = 1u;
                        }
                    }
                    if ((v7 != 0u && m_tmp.length >= v23 &&
                         ap_match_cost(st, m_tmp.offset, m_tmp.length) <
                         ap_match_cost(st, v87, v23)) || v79) {
L_105:
                        if (v7 == 0u) {
                            v90 = v23;
                            v89 = v87;
                            v78 = st->src;
                        }
                        v19 = v93;
                        ++v7;
                        goto L_111;
                    }
                }
            }
        }
        v19 = v93;
        goto L_68;
    }

L_147:
    while (v19 < length) {
        ap_encode_literal(st, st->src, v19);
        ++v19;
        ++st->src;
    }

    ap_putbit(st, 1);
    ap_putbit(st, 1);
    ap_putbit(st, 0);
    *st->dst = 0;
    st->dst++;
    *st->tag = (unsigned char)(*st->tag << (st->bitcount - 1u));

    if (callback != (ap_callback)0 &&
        !callback(length,
                  (unsigned int)(st->src - a2),
                  (unsigned int)(st->dst - a3),
                  cbparam)) {
        return (unsigned int)APLIB_ERROR;
    }
    return (unsigned int)(st->dst - a3);

L_fail:
    return (unsigned int)APLIB_ERROR;
}

/* --------------------------------------------------------------------- */
/* Decompression helpers                                                 */
/* --------------------------------------------------------------------- */

static int ap_getbit(const unsigned char **psrc, unsigned char *ptag)
{
    unsigned char tag = *ptag;
    unsigned int cf = (unsigned int)tag >> 7;
    unsigned char v = (unsigned char)(tag << 1);

    if (v == 0) {
        unsigned int b = *(*psrc)++;
        v = (unsigned char)(2u * b + 1u);
        cf = b >> 7;
    }
    *ptag = v;
    return (int)cf;
}

static unsigned int ap_getgamma(const unsigned char **psrc,
                                unsigned char *ptag)
{
    unsigned int v = 1u;
    do {
        v = (v << 1) + (unsigned int)ap_getbit(psrc, ptag);
    } while (ap_getbit(psrc, ptag));
    return v;
}

static void ap_copy_match(unsigned char *dst, unsigned int offset,
                          unsigned int len)
{
    unsigned int i;
    for (i = 0; i < len; ++i) {
        dst[i] = dst[i - offset];
    }
}

static unsigned int ap_depack_core(const void *source, void *destination)
{
    const unsigned char *src = (const unsigned char *)source;
    unsigned char *dst = (unsigned char *)destination;
    unsigned char tag = 0x80;
    unsigned int last = 0;
    unsigned int last_off = 0;

    *dst++ = *src++;
    last = 2u;

    for (;;) {
        if (!ap_getbit(&src, &tag)) {
            *dst++ = *src++;
            last = 2u;
            continue;
        }

        if (!ap_getbit(&src, &tag)) {
            unsigned int len = ap_getgamma(&src, &tag) - last;
            if (len == 0u) {
                len = ap_getgamma(&src, &tag);
                ap_copy_match(dst, last_off, len);
                dst += len;
                last = 1u;
                continue;
            }

            {
                unsigned int offset = ((len - 1u) << 8) |
                                      (unsigned int)*src++;
                unsigned int mlen = ap_getgamma(&src, &tag);
                if (offset >= 0x7D00u) {
                    mlen += 2u;
                } else if (offset >= 0x500u) {
                    mlen += 1u;
                } else if (offset <= 0x7Fu) {
                    mlen += 2u;
                }
                last_off = offset;
                ap_copy_match(dst, offset, mlen);
                dst += mlen;
                last = 1u;
            }
            continue;
        }

        if (!ap_getbit(&src, &tag)) {
            unsigned int b = (unsigned int)*src++;
            unsigned int offset = b >> 1;
            if (offset == 0u) {
                break;
            }
            {
                unsigned int len = 2u + (b & 1u);
                last_off = offset;
                ap_copy_match(dst, offset, len);
                dst += len;
                last = 1u;
            }
            continue;
        }

        {
            unsigned int val = 0;
            unsigned int k;
            last = 2u;
            for (k = 0; k < 4u; ++k) {
                val = (val << 1) + (unsigned int)ap_getbit(&src, &tag);
            }
            if (val == 0u) {
                *dst++ = 0;
            } else {
                *dst = *(dst - val);
                dst++;
            }
        }
    }

    return (unsigned int)(dst - (unsigned char *)destination);
}

/* --------------------------------------------------------------------- */
/* Safe decompression                                                    */
/* --------------------------------------------------------------------- */

struct ap_safe_bits {
    const unsigned char **psrc;
    unsigned int *prem;
    unsigned char *ptag;
};

static int ap_safe_getbit(struct ap_safe_bits *b)
{
    unsigned char tag = *b->ptag;
    unsigned int cf = (unsigned int)tag >> 7;
    unsigned char v = (unsigned char)(tag << 1);

    if (v == 0) {
        unsigned int byte;
        if (*b->prem == 0u) {
            return -1;
        }
        --*b->prem;
        byte = *(*b->psrc)++;
        v = (unsigned char)(2u * byte + 1u);
        cf = byte >> 7;
    }
    *b->ptag = v;
    return (int)cf;
}

static int ap_safe_gamma(struct ap_safe_bits *b, unsigned int *pvalue,
                         int *poverflow)
{
    unsigned int value = 1u;
    unsigned int bit;
    int sep;

    for (;;) {
        bit = (unsigned int)ap_safe_getbit(b);
        if (bit == (unsigned int)-1) {
            return -1;
        }
        if (value > (0xFFFFFFFFu - bit) / 2u) {
            *poverflow = 1;
            *pvalue = value;
            return 0;
        }
        value = value * 2u + bit;
        sep = ap_safe_getbit(b);
        if (sep < 0) {
            return -1;
        }
        if (!sep) {
            break;
        }
    }
    *poverflow = 0;
    *pvalue = value;
    return 0;
}

static unsigned int ap_depack_safe(const void *source,
                                   unsigned int srclen,
                                   void *destination,
                                   unsigned int dstlen)
{
    const unsigned char *src = (const unsigned char *)source;
    unsigned char *dst = (unsigned char *)destination;
    unsigned int src_rem = srclen;
    unsigned int dst_rem = dstlen;
    unsigned char tag = 0;
    unsigned int last = 0u;
    unsigned int last_off = 0u;
    struct ap_safe_bits bits;
    int overflow;
    unsigned int value;
    int bit;

    if (source == (const void *)0 || destination == (void *)0) {
        return (unsigned int)APLIB_ERROR;
    }

    bits.psrc = &src;
    bits.prem = &src_rem;
    bits.ptag = &tag;

    for (;;) {
        if (src_rem == 0u) {
            return (unsigned int)APLIB_ERROR;
        }
        --src_rem;
        {
            unsigned char lit = *src++;
            if (dst_rem == 0u) {
                return (unsigned int)APLIB_ERROR;
            }
            --dst_rem;
            *dst++ = lit;
        }
        last = 2u;

        for (;;) {
            bit = ap_safe_getbit(&bits);
            if (bit < 0) {
                return (unsigned int)APLIB_ERROR;
            }
            if (!bit) {
                break;
            }
            bit = ap_safe_getbit(&bits);
            if (bit < 0) {
                return (unsigned int)APLIB_ERROR;
            }
            if (!bit) {
                if (ap_safe_gamma(&bits, &value, &overflow) < 0) {
                    return (unsigned int)APLIB_ERROR;
                }
                if (overflow) {
                    return (unsigned int)APLIB_ERROR;
                }
                {
                    unsigned int diff = value - last;
                    last = 1u;
                    if (diff != 0u) {
                        unsigned int off_hi = diff - 1u;
                        unsigned int offset;
                        unsigned int length;
                        if (off_hi & 0xFF000000u) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        if (src_rem == 0u) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        --src_rem;
                        offset = (off_hi << 8) | (unsigned int)*src++;
                        last_off = offset;
                        if (ap_safe_gamma(&bits, &length, &overflow) < 0) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        if (overflow) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        if (offset < 0x80u) {
                            length += 2u;
                        } else if (offset >= 0x7D00u) {
                            length += 2u;
                        } else if (offset >= 0x500u) {
                            length += 1u;
                        }
                        if (offset > (unsigned int)(dst -
                                     (unsigned char *)destination)) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        if (dst_rem < length) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        dst_rem -= length;
                        ap_copy_match(dst, offset, length);
                        dst += length;
                        continue;
                    } else {
                        unsigned int length;
                        if (ap_safe_gamma(&bits, &length, &overflow) < 0) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        if (overflow) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        if (last_off > (unsigned int)(dst -
                                      (unsigned char *)destination)) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        if (dst_rem < length) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        dst_rem -= length;
                        ap_copy_match(dst, last_off, length);
                        dst += length;
                        continue;
                    }
                }
            } else {
                bit = ap_safe_getbit(&bits);
                if (bit < 0) {
                    return (unsigned int)APLIB_ERROR;
                }
                if (bit) {
                    unsigned int val = 0;
                    unsigned int k;
                    unsigned char out;
                    for (k = 0; k < 4u; ++k) {
                        bit = ap_safe_getbit(&bits);
                        if (bit < 0) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        val = (val << 1) + (unsigned int)bit;
                    }
                    if (val != 0u) {
                        if (val > (unsigned int)(dst -
                                   (unsigned char *)destination)) {
                            return (unsigned int)APLIB_ERROR;
                        }
                        out = *(dst - val);
                    } else {
                        out = 0;
                    }
                    if (dst_rem == 0u) {
                        return (unsigned int)APLIB_ERROR;
                    }
                    --dst_rem;
                    *dst++ = out;
                    last = 2u;
                } else {
                    unsigned int b;
                    unsigned int offset;
                    unsigned int length;
                    if (src_rem == 0u) {
                        return (unsigned int)APLIB_ERROR;
                    }
                    --src_rem;
                    b = (unsigned int)*src++;
                    offset = b >> 1;
                    if (offset == 0u) {
                        return (unsigned int)(dst -
                                     (unsigned char *)destination);
                    }
                    last_off = offset;
                    length = 2u + (b & 1u);
                    if (offset > (unsigned int)(dst -
                                  (unsigned char *)destination)) {
                        return (unsigned int)APLIB_ERROR;
                    }
                    if (dst_rem < length) {
                        return (unsigned int)APLIB_ERROR;
                    }
                    dst_rem -= length;
                    ap_copy_match(dst, offset, length);
                    dst += length;
                    last = 1u;
                }
            }
        }
    }
}

/* --------------------------------------------------------------------- */
/* Public API                                                            */
/* --------------------------------------------------------------------- */

unsigned int AP_CALL aP_workmem_size(unsigned int inputsize)
{
    (void)inputsize;
    return 655360u;
}

unsigned int AP_CALL aP_max_packed_size(unsigned int inputsize)
{
    return (inputsize >> 3) + inputsize + 64u;
}

unsigned int AP_CALL aP_pack(const void *source,
                               void *destination,
                               unsigned int length,
                               void *workmem,
                               ap_callback callback,
                               void *cbparam)
{
    ap_state state;

    if (length == 0u) {
        return 0u;
    }
    return ap_pack_internal(&state, source, destination, length,
                            workmem, callback, cbparam);
}

unsigned int AP_CALL aP_depack_asm(const void *source, void *destination)
{
    return ap_depack_core(source, destination);
}

unsigned int AP_CALL aP_depack_asm_fast(const void *source,
                                          void *destination)
{
    return ap_depack_core(source, destination);
}

unsigned int AP_CALL aP_depack_asm_safe(const void *source,
                                          unsigned int srclen,
                                          void *destination,
                                          unsigned int dstlen)
{
    return ap_depack_safe(source, srclen, destination, dstlen);
}

unsigned int AP_CALL aP_crc32(const void *source, unsigned int length)
{
    const unsigned char *p = (const unsigned char *)source;
    unsigned int crc;

    if (p == (const unsigned char *)0) {
        return 0u;
    }
    crc = 0xFFFFFFFFu;
    while (length-- != 0u) {
        crc ^= (unsigned int)*p++;
        crc = aP_crc_table[crc & 0xFFu] ^ (crc >> 8);
    }
    return ~crc;
}

unsigned int AP_CALL aPsafe_pack(const void *source,
                                   void *destination,
                                   unsigned int length,
                                   void *workmem,
                                   ap_callback callback,
                                   void *cbparam)
{
    unsigned char *dst = (unsigned char *)destination;
    unsigned int packed;

    if (source == (const void *)0 || dst == (unsigned char *)0 ||
        length == 0u) {
        return (unsigned int)APLIB_ERROR;
    }

    *(unsigned int *)(void *)(dst + 0) = 0x32335041u;
    *(unsigned int *)(void *)(dst + 4) = 24u;
    *(unsigned int *)(void *)(dst + 16) = length;
    *(unsigned int *)(void *)(dst + 20) = aP_crc32(source, length);

    packed = aP_pack(source, dst + 24, length, workmem, callback, cbparam);
    if (packed == (unsigned int)APLIB_ERROR) {
        return (unsigned int)APLIB_ERROR;
    }

    *(unsigned int *)(void *)(dst + 8) = packed;
    *(unsigned int *)(void *)(dst + 12) = aP_crc32(dst + 24, packed);
    return packed + 24u;
}

unsigned int AP_CALL aPsafe_check(const void *source)
{
    const unsigned int *h = (const unsigned int *)source;

    if (h[0] == 0x32335041u && h[1] >= 24u) {
        if (aP_crc32((const unsigned char *)source + h[1], h[2]) == h[3]) {
            return h[4];
        }
    }
    return (unsigned int)APLIB_ERROR;
}

unsigned int AP_CALL aPsafe_get_orig_size(const void *source)
{
    const unsigned int *h = (const unsigned int *)source;

    if (h[0] == 0x32335041u && h[1] >= 24u) {
        return h[4];
    }
    return (unsigned int)APLIB_ERROR;
}

unsigned int AP_CALL aPsafe_depack(const void *source,
                                     unsigned int srclen,
                                     void *destination,
                                     unsigned int dstlen)
{
    const unsigned char *src = (const unsigned char *)source;
    unsigned char *dst = (unsigned char *)destination;
    const unsigned int *h = (const unsigned int *)source;
    unsigned int header_size;
    unsigned int packed_size;
    unsigned int orig_size;
    unsigned int result;

    if (src == (const unsigned char *)0 ||
        dst == (unsigned char *)0 ||
        srclen < 24u ||
        h[0] != 0x32335041u) {
        return (unsigned int)APLIB_ERROR;
    }

    header_size = h[1];
    if (header_size < 24u || srclen < header_size) {
        return (unsigned int)APLIB_ERROR;
    }
    if (h[2] > srclen - header_size) {
        return (unsigned int)APLIB_ERROR;
    }

    packed_size = h[2];
    if (aP_crc32(src + header_size, packed_size) != h[3]) {
        return (unsigned int)APLIB_ERROR;
    }

    orig_size = h[4];
    if (orig_size > dstlen) {
        return (unsigned int)APLIB_ERROR;
    }

    result = aP_depack_asm_safe(src + header_size, packed_size,
                                dst, dstlen);
    if (result != orig_size) {
        return (unsigned int)APLIB_ERROR;
    }

    if (aP_crc32(dst, result) != h[5]) {
        return (unsigned int)APLIB_ERROR;
    }
    return result;
}

int AP_CALL DllEntryPoint(void *hinstDLL, unsigned int fdwReason,
                            void *lpReserved)
{
    (void)hinstDLL;
    (void)fdwReason;
    (void)lpReserved;
    return 1;
}
