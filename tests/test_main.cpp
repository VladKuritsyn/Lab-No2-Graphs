#include <catch2/catch_test_macros.hpp>
#include "Graph.h"
#include "GraphGenerator.h"
#include "EdgeListParser.h"
#include "MatrixParser.h"
#include "DimacsParser.h"
#include <chrono>
#include "Serializer.h"
#include <fstream>
#include <filesystem>

TEST_CASE("Создание пустого графа", "[graph]") {
    Graph g(5);
    REQUIRE(g.vertexCount() == 5);
    REQUIRE(g.edgeCount() == 0);
}

TEST_CASE("Добавление ребра", "[graph]") {
    Graph g(3);
    g.addEdge(0, 1);
    
    REQUIRE(g.edgeCount() == 1);
    REQUIRE(g.hasEdge(0, 1) == true);
    REQUIRE(g.hasEdge(1, 0) == true); // Неориентированный
}

TEST_CASE("Плотность полного графа", "[metric]") {
    Graph g(4);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(0, 3);
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 3);
    
    REQUIRE(g.getDensity() == 1.0);
}

TEST_CASE("Компоненты связности", "[metric]") {
    Graph g(6);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(3, 4);
    // Вершина 5 изолирована
    
    REQUIRE(g.getConnectedComponents() == 3);
}

TEST_CASE("Инвариант: дерево имеет n-1 ребро", "[invariant]") {
    // Пока заглушка - реализуем генератор позже
    // Этот тест покажем, когда добавим генераторы
    SUCCEED("Будет реализовано с генераторами");
}

TEST_CASE("Генератор полного графа Kn", "[generator]") {
    Graph g = GraphGenerator::generateComplete(5);
    
    REQUIRE(g.vertexCount() == 5);
    REQUIRE(g.edgeCount() == 10); // n*(n-1)/2 = 5*4/2
    REQUIRE(g.getDensity() == 1.0);
}

TEST_CASE("Генератор цикла Cn", "[generator]") {
    Graph g = GraphGenerator::generateCycle(6);
    
    REQUIRE(g.vertexCount() == 6);
    REQUIRE(g.edgeCount() == 6);
    REQUIRE(g.getConnectedComponents() == 1);
}

TEST_CASE("Генератор пути Pn", "[generator]") {
    Graph g = GraphGenerator::generatePath(5);
    
    REQUIRE(g.vertexCount() == 5);
    REQUIRE(g.edgeCount() == 4); // n-1
}

TEST_CASE("Инвариант: Дерево имеет n-1 ребро", "[generator][invariant]") {
    for (int n = 5; n <= 50; n++) {
        Graph t = GraphGenerator::generateTree(n);
        REQUIRE(t.edgeCount() == n - 1);
        REQUIRE(t.getConnectedComponents() == 1);
    }
}

TEST_CASE("Инвариант: Граф с k компонентами", "[generator][invariant]") {
    for (int k = 2; k <= 5; k++) {
        Graph g = GraphGenerator::generateWithComponents(20, k);
        REQUIRE(g.getConnectedComponents() == k);
    }
}

TEST_CASE("Инвариант: Граф с мостами", "[generator][invariant]") {
    // Проверяем, что граф генерируется без ошибок
    Graph g = GraphGenerator::generateWithBridges(10, 3);
    REQUIRE(g.vertexCount() == 10);
    // Точную проверку мостов добавим после реализации алгоритма
}

TEST_CASE("Парсер списка рёбер", "[parser]") {
    std::string data = 
        "0 1\n"
        "1 2\n"
        "2 0\n";
    
    EdgeListParser parser;
    Graph g = parser.parseFromString(data);
    
    REQUIRE(g.vertexCount() == 3);
    REQUIRE(g.edgeCount() == 3);
}

TEST_CASE("Парсер матрицы смежности", "[parser]") {
    std::string data = 
        "0 1 1\n"
        "1 0 1\n"
        "1 1 0\n";
    
    MatrixParser parser;
    Graph g = parser.parseFromString(data);
    
    REQUIRE(g.vertexCount() == 3);
    REQUIRE(g.edgeCount() == 3);
}

TEST_CASE("Парсер DIMACS формата", "[parser]") {
    std::string data = 
        "c Это комментарий\n"
        "p edge 4 5\n"
        "e 1 2\n"
        "e 2 3\n"
        "e 3 4\n"
        "e 4 1\n"
        "e 1 3\n";
    
    DimacsParser parser;
    Graph g = parser.parseFromString(data);
    
    REQUIRE(g.vertexCount() == 4);
    REQUIRE(g.edgeCount() == 5);
}

TEST_CASE("Инвариант: Парсер сохраняет структуру", "[parser][invariant]") {
    // Генерируем граф, сохраняем в строку, парсим обратно
    Graph original = GraphGenerator::generateCycle(10);
    
    // Пока простая проверка - в будущем добавим сериализацию
    REQUIRE(original.vertexCount() == 10);
    REQUIRE(original.edgeCount() == 10);
}

TEST_CASE("Двудольность: полный двудольный граф", "[metric]") {
    Graph g = GraphGenerator::generateCompleteBipartite(3, 4);
    REQUIRE(g.isBipartite() == true);
}

TEST_CASE("Двудольность: цикл чётной длины", "[metric]") {
    Graph g = GraphGenerator::generateCycle(6);
    REQUIRE(g.isBipartite() == true);
}

TEST_CASE("Двудольность: цикл нечётной длины", "[metric]") {
    Graph g = GraphGenerator::generateCycle(5);
    REQUIRE(g.isBipartite() == false);
}

TEST_CASE("Двудольность: полный граф K3", "[metric]") {
    Graph g = GraphGenerator::generateComplete(3);
    REQUIRE(g.isBipartite() == false);
}

TEST_CASE("Транзитивность: полный граф", "[metric]") {
    Graph g = GraphGenerator::generateComplete(4);
    // В полном графе все возможные треугольники есть
    REQUIRE(g.getTransitivity() == 1.0);
}

TEST_CASE("Транзитивность: цикл", "[metric]") {
    Graph g = GraphGenerator::generateCycle(5);
    // В цикле нет треугольников
    REQUIRE(g.getTransitivity() == 0.0);
}

TEST_CASE("Инвариант: Кэширование метрик", "[metric][invariant]") {
    Graph g = GraphGenerator::generateComplete(10);
    
    // Первый вызов
    auto start = std::chrono::high_resolution_clock::now();
    g.getTransitivity();
    auto end = std::chrono::high_resolution_clock::now();
    auto first_call = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    // Второй вызов (из кеша)
    start = std::chrono::high_resolution_clock::now();
    g.getTransitivity();
    end = std::chrono::high_resolution_clock::now();
    auto second_call = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    // Второй вызов должен быть значительно быстрее
    REQUIRE(second_call < first_call);
}

TEST_CASE("Сериализатор .edges: простой граф", "[serializer]") {
    Graph g(3);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    
    EdgesSerializer serializer;
    std::string result = serializer.toString(g);
    
    REQUIRE(result.find("0 1") != std::string::npos);
    REQUIRE(result.find("1 2") != std::string::npos);
}

TEST_CASE("Сериализатор GraphViz: простой граф", "[serializer]") {
    Graph g(3);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    
    GraphVizSerializer serializer;
    std::string result = serializer.toString(g);
    
    REQUIRE(result.find("graph G {") != std::string::npos);
    REQUIRE(result.find("0 -- 1") != std::string::npos);
    REQUIRE(result.find("1 -- 2") != std::string::npos);
}

TEST_CASE("Сериализатор GraphViz: с подсветкой рёбер", "[serializer]") {
    Graph g(4);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    
    GraphVizSerializer serializer;
    std::vector<int> highlighted = {0, 1, 2, 3}; // Подсветить рёбра 0-1 и 2-3
    
    std::string result = serializer.generateDot(g, highlighted, "red");
    
    REQUIRE(result.find("color=red") != std::string::npos);
}

TEST_CASE("Сериализатор: сохранение в файл", "[serializer]") {
    Graph g(3);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    
    std::string filename = "test_output.dot";
    
    GraphVizSerializer serializer;
    serializer.save(g, filename);
    
    // Проверяем, что файл создан
    std::ifstream file(filename);
    REQUIRE(file.is_open());
    
    // Проверяем содержимое
    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    REQUIRE(content.find("graph G {") != std::string::npos);
    
    // Удаляем тестовый файл
    file.close();
    std::remove(filename.c_str());
}

TEST_CASE("Инвариант: Сериализация -> Парсинг -> тот же граф", "[serializer][invariant]") {
    Graph original = GraphGenerator::generateCycle(6);
    
    EdgesSerializer edgeSerializer;
    std::string edgesData = edgeSerializer.toString(original);
    
    EdgeListParser parser;
    Graph restored = parser.parseFromString(edgesData);
    
    REQUIRE(restored.vertexCount() == original.vertexCount());
    REQUIRE(restored.edgeCount() == original.edgeCount());
}

TEST_CASE("Мосты: дерево имеет n-1 мост", "[metric]") {
    Graph g = GraphGenerator::generateTree(10);
    REQUIRE(g.getBridgesCount() == 9); // Все рёбра в дереве — мосты
}

TEST_CASE("Мосты: цикл не имеет мостов", "[metric]") {
    Graph g = GraphGenerator::generateCycle(6);
    REQUIRE(g.getBridgesCount() == 0);
}

TEST_CASE("Мосты: полный граф не имеет мостов", "[metric]") {
    Graph g = GraphGenerator::generateComplete(5);
    REQUIRE(g.getBridgesCount() == 0);
}

TEST_CASE("Точки сочленения: путь имеет n-2 точки", "[metric]") {
    Graph g = GraphGenerator::generatePath(5);
    // В пути все внутренние вершины — точки сочленения
    REQUIRE(g.getArticulationPointsCount() == 3); // Вершины 1, 2, 3
}

TEST_CASE("Точки сочленения: цикл не имеет точек сочленения", "[metric]") {
    Graph g = GraphGenerator::generateCycle(6);
    REQUIRE(g.getArticulationPointsCount() == 0);
}

TEST_CASE("Точки сочленения: звезда имеет 1 точку", "[metric]") {
    Graph g = GraphGenerator::generateStar(6);
    REQUIRE(g.getArticulationPointsCount() == 1); // Центр
}

TEST_CASE("Инвариант: Мосты и компоненты", "[metric][invariant]") {
    Graph g = GraphGenerator::generateWithBridges(10, 3);
    // Граф с 3 мостами должен иметь хотя бы 3 моста
    REQUIRE(g.getBridgesCount() >= 3);
}

TEST_CASE("GML сериализатор: простой граф", "[serializer]") {
    Graph g(3);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    
    GmlSerializer serializer;
    std::string result = serializer.toString(g);
    
    REQUIRE(result.find("graph [") != std::string::npos);
    REQUIRE(result.find("directed 0") != std::string::npos);
    REQUIRE(result.find("node [") != std::string::npos);
    REQUIRE(result.find("edge [") != std::string::npos);
    REQUIRE(result.find("source 0") != std::string::npos);
    REQUIRE(result.find("target 1") != std::string::npos);
}

TEST_CASE("GML сериализатор: сохранение в файл", "[serializer]") {
    Graph g(3);
    g.addEdge(0, 1);
    
    std::string filename = "test_output.gml";
    
    GmlSerializer serializer;
    serializer.save(g, filename);
    
    std::ifstream file(filename);
    REQUIRE(file.is_open());
    
    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    REQUIRE(content.find("graph [") != std::string::npos);
    
    file.close();
    std::remove(filename.c_str());
}

TEST_CASE("Инвариант: GML -> Парсинг -> тот же граф", "[serializer][invariant]") {
    Graph original = GraphGenerator::generateCycle(6);
    
    GmlSerializer gmlSerializer;
    std::string gmlData = gmlSerializer.toString(original);
    
    // GML парсер пока не реализован, но можно проверить структуру
    REQUIRE(gmlData.find("graph [") != std::string::npos);
    REQUIRE(gmlData.find("directed 0") != std::string::npos);
}