#!/usr/bin/perl
use strict;
use warnings;
use URI::Escape;

my $q = shift @ARGV || exit;
my $enc = uri_escape($q);
my $html = `curl -sA "Mozilla/5.0" "https://duckduckgo.com"`;

my $count = 0;
while ($html =~ m{<a[^>]+class="result__a"[^>]+href="([^"]+)"[^>]*>(.*?)</a>}gsi) {
    my ($url, $title) = ($1, $2);
    $title =~ s/<[^>]+>//g;
    $title =~ s/^\s+|\s+$//g;
    if ($url =~ m{uddg=([^&]+)}) { $url = uri_unescape($1); }
    next if $url =~ m{duckduckgo\.com/y\.js}; # Skip ad links!
    print "$title|$url\n";
    last if ++$count >= 12;
}
