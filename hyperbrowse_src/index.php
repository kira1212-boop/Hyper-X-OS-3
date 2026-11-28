<?php
$query = isset($_GET['q']) ? trim($_GET['q']) : '';
$results = [];

if ($query !== '') {
    $safe_q = escapeshellarg($query);
    $output = shell_exec("perl search.pl $safe_q");
    if ($output) {
        foreach (explode("\n", trim($output)) as $line) {
            if (strpos($line, '|') !== false) {
                list($title, $url) = explode('|', $line, 2);
                $results[] = ['title' => $title, 'url' => $url];
            }
        }
    }
}
?>
<!DOCTYPE html>
<html>
<head><title>HyperBrowse v0.10 Search</title></head>
<body>
    <h1>HyperBrowse v0.10</h1>
    <p>Zero-bloat local HTML search engine (PHP + Perl + SQLite).</p>
    <hr>
    <?php if ($query !== ''): ?>
        <h3>Search Results for "<?= htmlspecialchars($query) ?>":</h3>
        <?php if (count($results) > 0): ?>
            <?php foreach ($results as $row): ?>
                <p>
                    * <?= htmlspecialchars($row['title']) ?><br>
                      URL: <?= htmlspecialchars($row['url']) ?>
                </p>
            <?php endforeach; ?>
        <?php else: ?>
            <p>No local pages found. Add more via indexer.pl.</p>
        <?php endif; ?>
    <?php else: ?>
        <p>Type a keyword (e.g. wiki, python, hyperbrowse) in the top bar and press Enter!</p>
    <?php endif; ?>
</body>
</html>
