#!/usr/bin/env perl
use strict;
use warnings;

# Print HTTP header
print "HTTP/1.0 200 OK\r\n";
print "Content-Type: text/html\n\n";

# Read environment variables
my $method = $ENV{'REQUEST_METHOD'} // '';
my $content_length = $ENV{'CONTENT_LENGTH'} // 0;

# Read POST body if applicable
my $body = '';
if ($method eq 'POST' && $content_length > 0) {
    read(STDIN, $body, $content_length);
}

# Parse form data manually
my %form;
foreach my $pair (split /&/, $body) {
    my ($key, $value) = split /=/, $pair, 2;
    next unless defined $key;
    $value = '' unless defined $value;
    $key   =~ tr/+/ /;
    $value =~ tr/+/ /;
    $key   = uri_unescape($key);
    $value = uri_unescape($value);
    $form{$key} = $value;
}

# Output HTML with modern styling
print <<'HTML';
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>TODO Analysis Result - CGI Scripts</title>
    <style>
        @import url('https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600;700&display=swap');
        
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }

        :root {
            --primary-gradient: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            --glass-bg: rgba(255, 255, 255, 0.1);
            --glass-border: rgba(255, 255, 255, 0.2);
            --text-primary: #ffffff;
            --text-secondary: rgba(255, 255, 255, 0.8);
            --dark-gradient: linear-gradient(135deg, #0c0c0c 0%, #1a1a1a 100%);
        }

        body {
            font-family: 'Inter', sans-serif;
            background: var(--dark-gradient);
            min-height: 100vh;
            padding: 2rem;
        }

        .result-container {
            max-width: 800px;
            margin: 0 auto;
            background: var(--glass-bg);
            backdrop-filter: blur(20px);
            border: 1px solid var(--glass-border);
            border-radius: 24px;
            padding: 3rem 2rem;
            box-shadow: 0 20px 60px rgba(0, 0, 0, 0.3);
        }

        .header {
            text-align: center;
            margin-bottom: 3rem;
        }

        .icon {
            font-size: 4rem;
            margin-bottom: 1rem;
        }

        .result-title {
            font-size: 2rem;
            font-weight: 600;
            color: var(--text-primary);
            margin-bottom: 1rem;
            background: linear-gradient(135deg, #a855f7, #7c3aed);
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
            background-clip: text;
        }

        .code-section {
            background: rgba(0, 0, 0, 0.3);
            border-radius: 12px;
            padding: 1.5rem;
            margin-bottom: 2rem;
            border: 1px solid rgba(255, 255, 255, 0.1);
        }

        .section-title {
            color: var(--text-primary);
            font-weight: 600;
            margin-bottom: 1rem;
            font-size: 1.2rem;
        }

        .code-block {
            background: rgba(0, 0, 0, 0.5);
            border-radius: 8px;
            padding: 1rem;
            font-family: 'Monaco', 'Menlo', 'Ubuntu Mono', monospace;
            font-size: 0.9rem;
            line-height: 1.4;
            color: #e5e7eb;
            white-space: pre-wrap;
            overflow-x: auto;
        }

        .todo-list {
            list-style: none;
        }

        .todo-item {
            background: rgba(168, 85, 247, 0.1);
            border-left: 3px solid #a855f7;
            padding: 1rem;
            margin-bottom: 0.5rem;
            border-radius: 0 8px 8px 0;
            font-family: 'Monaco', monospace;
            font-size: 0.9rem;
            color: var(--text-primary);
        }

        .no-todos {
            background: rgba(34, 197, 94, 0.1);
            border-left: 3px solid #22c55e;
            padding: 1rem;
            border-radius: 0 8px 8px 0;
            color: #86efac;
            text-align: center;
        }

        .back-btn {
            background: var(--primary-gradient);
            color: white;
            border: none;
            padding: 0.75rem 2rem;
            border-radius: 12px;
            font-weight: 600;
            text-decoration: none;
            display: inline-block;
            margin-top: 2rem;
            transition: all 0.3s ease;
        }

        .back-btn:hover {
            transform: translateY(-2px);
            box-shadow: 0 8px 25px rgba(168, 85, 247, 0.3);
        }

        .stats {
            display: flex;
            gap: 2rem;
            justify-content: center;
            margin-bottom: 2rem;
        }

        .stat-item {
            text-align: center;
            background: rgba(255, 255, 255, 0.05);
            padding: 1rem;
            border-radius: 12px;
            min-width: 100px;
        }

        .stat-number {
            font-size: 2rem;
            font-weight: 700;
            color: #a855f7;
        }

        .stat-label {
            color: var(--text-secondary);
            font-size: 0.9rem;
        }
    </style>
</head>
<body>
    <div class="result-container">
        <div class="header">
            <div class="icon">📝</div>
            <h2 class="result-title">TODO Analysis Complete</h2>
        </div>
HTML

if ($form{'code'} && $form{'code'} ne '') {
    my $code = $form{'code'};
    
    # Escape HTML in code
    $code =~ s/</&lt;/g;
    $code =~ s/>/&gt;/g;
    
    print "<div class='code-section'>\n";
    print "<div class='section-title'>📄 Submitted Code:</div>\n";
    print "<div class='code-block'>$code</div>\n";
    print "</div>\n";

    # Count lines and TODOs
    my @lines = split /\n/, $form{'code'};
    my $line_count = scalar @lines;
    my @todos = ();
    my $todo_count = 0;

    foreach my $line (@lines) {
        if ($line =~ /TODO/i) {
            # Escape HTML in TODO line
            my $escaped_line = $line;
            $escaped_line =~ s/</&lt;/g;
            $escaped_line =~ s/>/&gt;/g;
            push @todos, $escaped_line;
            $todo_count++;
        }
    }

    # Display statistics
    print "<div class='stats'>\n";
    print "<div class='stat-item'>\n";
    print "<div class='stat-number'>$line_count</div>\n";
    print "<div class='stat-label'>Lines of Code</div>\n";
    print "</div>\n";
    print "<div class='stat-item'>\n";
    print "<div class='stat-number'>$todo_count</div>\n";
    print "<div class='stat-label'>TODOs Found</div>\n";
    print "</div>\n";
    print "</div>\n";

    print "<div class='code-section'>\n";
    print "<div class='section-title'>🎯 TODO Items Found:</div>\n";
    print "<ul class='todo-list'>\n";

    if (@todos) {
        foreach my $todo (@todos) {
            print "<li class='todo-item'>$todo</li>\n";
        }
    } else {
        print "<li class='no-todos'>🎉 No TODO items found! Your code looks complete.</li>\n";
    }
    
    print "</ul>\n";
    print "</div>\n";
} else {
    print "<div class='code-section'>\n";
    print "<div class='section-title'>⚠️ No Code Provided</div>\n";
    print "<div class='no-todos'>Please submit some code to analyze for TODO comments.</div>\n";
    print "</div>\n";
}

print <<'HTML';
        <div style="text-align: center;">
            <a href="../CGI/" class="back-btn">← Back to CGI Scripts</a>
        </div>
    </div>
</body>
</html>
HTML

# --- Helper: URI unescape ---
sub uri_unescape {
    my $str = shift;
    $str =~ s/%([0-9A-Fa-f]{2})/chr(hex($1))/eg;
    return $str;
}