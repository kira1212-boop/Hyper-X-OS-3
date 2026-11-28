#!/usr/bin/perl
use strict;
use warnings;
use DBI;

my $dbh = DBI->connect("dbi:SQLite:dbname=hyperbrowse.db","","") or die $DBI::errstr;

my ($title, $url, $keywords) = @ARGV;
die "Usage: perl indexer.pl <Title> <URL> <Keywords>\n" unless $keywords;

my $sth = $dbh->prepare("INSERT INTO search_index (title, url, keywords) VALUES (?, ?, ?)");
$sth->execute($title, $url, $keywords);

print "Indexed: $title ($url)\n";
$dbh->disconnect();
