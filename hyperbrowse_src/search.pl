#!/usr/bin/perl
use strict;
use warnings;
use DBI;

my $query = $ARGV[0] // '';
my $dbh = DBI->connect("dbi:SQLite:dbname=hyperbrowse.db","","") or die $DBI::errstr;

my $sth = $dbh->prepare("SELECT title, url FROM search_index WHERE keywords LIKE ? OR title LIKE ?");
$sth->execute("%$query%", "%$query%");

while (my @row = $sth->fetchrow_array) {
    print "$row[0]|$row[1]\n";
}
$dbh->disconnect();
