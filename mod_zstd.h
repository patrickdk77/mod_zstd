/* Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.
 * The ASF licenses this file to You under the Apache License, Version 2.0
 * (the "License"); you may not use this file except in compliance with
 * the License.  You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define MOD_ZSTD_VERSION "1.0.3"

#define ZSTD_DEFAULT_COMPRESSION_LEVEL 15

/* Level 19's window, hash and chain logs, the most any level up to 19
 * uses. Levels above 19 are held to them.
 */
#define ZSTD_CAP_WINDOW_LOG 23
#define ZSTD_CAP_HASH_LOG 22
#define ZSTD_CAP_CHAIN_LOG 24

#define ZSTD_DCZ_HASH_LEN 32
#define ZSTD_DCZ_HEADER_LEN 40
#define ZSTD_DCZ_MAX_SIZE (100 * 1024 * 1024)
#define ZSTD_DCZ_TABLE_LOG_MIN 18
#define ZSTD_DCZ_WINDOW_LOG_MAX 27
#define ZSTD_DCZ_CDICT_COPY_MAX (1152 * 1024)
#define ZSTD_DCZ_ZST_LEVEL 12
#define ZSTD_DCZ_DEFAULT_URI "/zstd-dcz-dictionary"

typedef enum {
    ETAG_MODE_ADDSUFFIX = 0,
    ETAG_MODE_NOCHANGE = 1,
    ETAG_MODE_REMOVE = 2
} etag_mode_e;
	
typedef enum {
    STATIC_MODE_OFF = 0,
    STATIC_MODE_ON = 1,
    STATIC_MODE_ALWAYS = 2
} static_mode_e;

/* The hash comes from the file name, not from the bytes. */
typedef struct zstd_dcz_dict_t {
    const char *file;
    const char *data;
    apr_size_t size;
    const char *zst;
    apr_size_t zst_size;
    const char *etag;
    const char *zst_etag;
    const char *br;
    apr_size_t br_size;
    const char *br_etag;
    unsigned char hash[ZSTD_DCZ_HASH_LEN];
    unsigned char header[ZSTD_DCZ_HEADER_LEN];
    char hex[2 * ZSTD_DCZ_HASH_LEN + 1];
} zstd_dcz_dict_t;

typedef struct zstd_dcz_cdict_t {
    zstd_dcz_dict_t *dict;
    int level;
    int window_log;
    int attach;
    ZSTD_CDict *cdict;
} zstd_dcz_cdict_t;

/* What one configuration load has read and built */
typedef struct zstd_dcz_load_t {
    apr_array_header_t *dicts;
    apr_array_header_t *cdicts;
} zstd_dcz_load_t;

typedef struct zstd_server_config_t {
    int compression_level, workers;
    etag_mode_e etag_mode;
    const char *note_ratio_name;
    const char *note_input_name;
    const char *note_output_name;
    unsigned int compression_level_set:1;
    unsigned int etag_mode_set:1;
    zstd_dcz_dict_t *dcz_dict;
    const ap_directive_t *dcz_directive;
    const char *dcz_uri;
    zstd_dcz_cdict_t *dcz_cdict;
    const char *dcz_link;
} zstd_server_config_t;

/* -1 in a field means not set here */
typedef struct zstd_dir_config_t {
    apr_off_t min_length;
    int target_cblock_size;
    int static_mode;
    int dcz;
    int dcz_offer;
} zstd_dir_config_t;

#define ZSTD_Q_UNSET -1

typedef struct zstd_field_t {
    int n;
    const char *value;
} zstd_field_t;

/* q values from Accept-Encoding, in thousandths */
typedef struct zstd_accept_t {
    int zstd;
    int dcz;
    int br;
    int gzip;
} zstd_accept_t;

typedef struct zstd_ctx_t {
    ZSTD_CCtx *cctx;
    int workers;
    apr_bucket_brigade *bb;
    char *buffer;
    apr_size_t buffer_size;
    apr_size_t out_pos;
    apr_off_t length;
    apr_off_t total_in;
    apr_off_t total_out;
    int ended;
    int failed;
    int broken;
} zstd_ctx_t;
