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

typedef struct zstd_server_config_t {
    int compression_level, workers;
    etag_mode_e etag_mode;
    const char *note_ratio_name;
    const char *note_input_name;
    const char *note_output_name;
    unsigned int compression_level_set:1;
    unsigned int etag_mode_set:1;
} zstd_server_config_t;

/* -1 in a field means not set here */
typedef struct zstd_dir_config_t {
    apr_off_t min_length;
    int target_cblock_size;
    int static_mode;
} zstd_dir_config_t;

#define ZSTD_Q_UNSET -1

/* q values from Accept-Encoding, in thousandths */
typedef struct zstd_accept_t {
    int zstd;
    int br;
    int gzip;
} zstd_accept_t;

typedef struct zstd_ctx_t {
    ZSTD_CCtx *cctx;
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
