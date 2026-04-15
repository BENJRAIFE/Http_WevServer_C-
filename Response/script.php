<?php
echo "Content-Type: text/html\r\n\r\n";
echo "<h1>Hello  from PHP!</h1>";
echo "<p> Current time "  date('Y-m-d H:i:s') . "</p>";
echo "<p>METHOD: " . $_SERVER['REQUEST_METHOD'] . "</p>";
?>