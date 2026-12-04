# Directive checks and the startup line.

use strict;
use warnings;

use Test::More;
use ZstdTest;

my ($rc, $out) = config_test(conf => "ZstdCompressionLevel 23\n");
isnt($rc, 0, 'level 23 is rejected');
like($out, qr/ZstdCompressionLevel must be between -\d+ and 22/, 'level 23: message');

($rc, $out) = config_test(conf => "ZstdCompressionLevel 22\nZstdCompressionLevel -5\n");
is($rc, 0, 'levels 22 and -5 are accepted') or diag($out);

($rc, $out) = config_test(conf => "ZstdAlterETag Sometimes\n");
isnt($rc, 0, 'unknown ZstdAlterETag value is rejected');
like($out, qr/ZstdAlterETag accepts only 'AddSuffix', 'NoChange' and 'Remove'/, 'ZstdAlterETag: message');

($rc, $out) = config_test(conf => "ZstdFilterNote Speed x\n");
isnt($rc, 0, 'unknown ZstdFilterNote type is rejected');
like($out, qr/Unknown ZstdFilterNote type 'Speed'/, 'ZstdFilterNote: message');

my $s = start_httpd(conf => "ZstdCompressionLevel 7\n");
like($s->error_log, qr/AH30307: mod_zstd cl:7, wk:\d+ \(v1\.0\.3, zstd \d+\.\d+\.\d+\)/,
     'startup line names the level, workers and versions');
$s->stop;

$s = start_httpd();
like($s->error_log, qr/mod_zstd cl:15,/, 'default level is 15');

done_testing();
