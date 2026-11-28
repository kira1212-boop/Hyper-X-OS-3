CREATE TABLE IF NOT EXISTS search_index (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    title TEXT NOT NULL,
    url TEXT NOT NULL,
    keywords TEXT NOT NULL
);

INSERT INTO search_index (title, url, keywords) VALUES 
('HyperBrowse v0.10 Home', 'http://localhost:8000/index.php', 'hyperbrowse home search start'),
('Wikipedia', 'https://wikipedia.org', 'encyclopedia wiki knowledge research'),
('Python Documentation', 'https://python.org', 'python programming code docs');

CREATE TABLE IF NOT EXISTS school_news (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    headline TEXT NOT NULL,
    summary TEXT NOT NULL
);

INSERT INTO school_news (headline, summary) VALUES 
('HyperBrowse v0.10 Released!', 'Built with Python, C, C++, Rust, PHP, Perl, and SQLite.'),
('Science Fair Next Friday', 'Submit your computer science projects in Room 204.'),
('Zero-Bloat Web Initiative', 'Students replace heavy search engines with local SQL indexing.');
