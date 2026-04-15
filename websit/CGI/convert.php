#!/usr/bin/env php
<?php
// Binary-safe STDIN reader
function read_stdin_bytes($length) {
    $data = '';
    $fh = fopen('php://stdin', 'rb');
    while ($length > 0 && !feof($fh)) {
        $chunk = fread($fh, $length);
        if ($chunk === false) break;
        $data .= $chunk;
        $length -= strlen($chunk);
    }
    fclose($fh);
    return $data;
}

// Read POST data properly with fallback
$input = [];
if ($_SERVER['REQUEST_METHOD'] === 'POST' && !empty($_POST)) {
    $input = $_POST;
} elseif ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $contentLength = isset($_SERVER['CONTENT_LENGTH']) ? (int)$_SERVER['CONTENT_LENGTH'] : 0;
    $rawBody = $contentLength > 0 ? read_stdin_bytes($contentLength) : '';

    if (stripos($_SERVER['CONTENT_TYPE'] ?? '', 'application/x-www-form-urlencoded') === 0) {
        parse_str($rawBody, $input);
    } else {
        // Store raw body for debugging or custom parsing
        $input['_raw'] = $rawBody;
    }
} else {
    $input = $_GET;
}

echo "HTTP/1.0 200 OK\r\n";
echo "Content-Type: text/html\n\n";

?>
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Conversion Result - CGI Scripts</title>
    <style>
        @import url('https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600;700&display=swap');
        * { margin: 0; padding: 0; box-sizing: border-box; }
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
            display: flex;
            align-items: center;
            justify-content: center;
            padding: 2rem;
        }
        .result-container {
            background: var(--glass-bg);
            backdrop-filter: blur(20px);
            border: 1px solid var(--glass-border);
            border-radius: 24px;
            padding: 3rem 2rem;
            max-width: 500px;
            width: 100%;
            text-align: center;
            box-shadow: 0 20px 60px rgba(0, 0, 0, 0.3);
        }
        .icon { font-size: 4rem; margin-bottom: 1rem; }
        .result-title {
            font-size: 2rem; font-weight: 600; color: var(--text-primary);
            margin-bottom: 2rem;
            background: linear-gradient(135deg, #a855f7, #7c3aed);
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
            background-clip: text;
        }
        .result-item {
            background: rgba(255, 255, 255, 0.05);
            border-radius: 12px;
            padding: 1rem;
            margin-bottom: 1rem;
            display: flex;
            justify-content: space-between;
            align-items: center;
        }
        .result-label { color: var(--text-secondary); font-weight: 500; }
        .result-value {
            color: var(--text-primary); font-weight: 600;
            font-family: 'Monaco', monospace;
            background: rgba(168, 85, 247, 0.2);
            padding: 0.5rem 1rem;
            border-radius: 8px;
        }
        .back-btn {
            background: var(--primary-gradient); color: white; border: none;
            padding: 0.75rem 2rem; border-radius: 12px; font-weight: 600;
            text-decoration: none; display: inline-block; margin-top: 2rem;
            transition: all 0.3s ease;
        }
        .back-btn:hover {
            transform: translateY(-2px);
            box-shadow: 0 8px 25px rgba(168, 85, 247, 0.3);
        }
        .error {
            background: linear-gradient(135deg, rgba(239, 68, 68, 0.2), rgba(185, 28, 28, 0.2));
            border: 1px solid rgba(239, 68, 68, 0.3);
            padding: 1rem; border-radius: 12px; color: #fca5a5; margin-bottom: 2rem;
        }
    </style>
</head>
<body>
    <div class="result-container">
        <?php
        if (isset($input['number']) && isset($input['base'])) {
            $number = (int)$input['number'];
            $base = strtolower($input['base']);
            $converted = "";
            $base_name = "";

            switch ($base) {
                case "binary":
                    $converted = decbin($number);
                    $base_name = "Binary (Base 2)";
                    $icon = "🔢";
                    break;
                case "octal":
                    $converted = decoct($number);
                    $base_name = "Octal (Base 8)";
                    $icon = "🔢";
                    break;
                case "hex":
                case "hexadecimal":
                    $converted = strtoupper(dechex($number));
                    $base_name = "Hexadecimal (Base 16)";
                    $icon = "🔢";
                    break;
                default:
                    echo "<div class='icon'>❌</div>";
                    echo "<h2 class='result-title'>Error</h2>";
                    echo "<div class='error'>Unknown base '$base'</div>";
                    echo "<a href='javascript:history.back()' class='back-btn'>← Go Back</a>";
                    echo "</div></body></html>";
                    exit;
            }

            echo "<div class='icon'>$icon</div>";
            echo "<h2 class='result-title'>Conversion Result</h2>";
            echo "<div class='result-item'><span class='result-label'>Original Number:</span><span class='result-value'>$number</span></div>";
            echo "<div class='result-item'><span class='result-label'>Target Base:</span><span class='result-value'>$base_name</span></div>";
            echo "<div class='result-item'><span class='result-label'>Converted Value:</span><span class='result-value'>$converted</span></div>";
        } else {
            echo "<div class='icon'>⚠️</div>";
            echo "<h2 class='result-title'>No Data</h2>";
            echo "<div class='error'>No form data received. Please try again.</div>";
        }
        ?>
        <a href="../CGI/" class="back-btn">← Back to CGI Scripts</a>
    </div>
</body>
</html>
