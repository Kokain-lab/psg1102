<?php

require __DIR__ . '/../psg1102r1.php';

$cases = json_decode(file_get_contents(__DIR__ . '/psg1102r1-cases.json'), true);
$bad = 0;
foreach ($cases['lines'] as $c) {
    if (psg1102r1_B_b__Setting_of_the_Line($c['text']) !== $c['lines']) {
        $bad++;
        echo 'lines ', json_encode($c['text']), "\n";
    }
}
foreach ($cases['width'] as $c) {
    if (abs(psg1102r1_B_b__Width($c['available'], $c['tabs'], $c['tabWidth']) - $c['out']) > 1e-9) {
        $bad++;
        echo 'width ', json_encode($c), "\n";
    }
}
foreach ($cases['spacing'] as $c) {
    if (abs(psg1102r1_B_b__Spacing($c['width'], $c['natural'], $c['gaps']) - $c['out']) > 1e-9) {
        $bad++;
        echo 'spacing ', json_encode($c), "\n";
    }
}
foreach ($cases['properties'] as $k => $v) {
    $got = $k === 'count' ? count(psg1102r1_Table_B_3__Properties) : (psg1102r1_Table_B_3__Properties[$k] ?? null);
    if ($got !== $v) {
        $bad++;
        echo 'property ', $k, "\n";
    }
}
echo $bad ? "php: $bad failed\n" : "php: ok\n";
exit($bad ? 1 : 0);
