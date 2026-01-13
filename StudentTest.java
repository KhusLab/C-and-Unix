import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

import java.util.HashMap;
import java.util.Map;
import java.util.Random;

public class StudentTest {

    @Test
    public void test()
    {

    }

    @Test
    public void test_empty_graph()
    {
        Graph<Integer> empty_graph = new UndirectedAdjacencyList(0);
        HashMap<Integer, Integer> representative = new HashMap<>();
        ConnectedComponents.connected_components(empty_graph, representative);
        assertEquals(0, representative.size());

        HashMap<Integer, Integer> result = new HashMap<>();
        assertEquals(representative, result);
    }

    @Test
    public void test_single_vertex()
    {
        Graph<Integer> single_vertex = new UndirectedAdjacencyList(1);
        HashMap<Integer, Integer> representative = new HashMap<>();
        ConnectedComponents.connected_components(single_vertex, representative);
        assertEquals(1, representative.size());
        assertEquals(0, representative.get(0));

        HashMap<Integer, Integer> result = new HashMap<>();
        result.put(0,0);
        assertEquals(representative, result);
    }



    @Test
    public void test_random_graph()
    {
        for (int loop = 0; loop < 10; ++loop)
        {
            Random random = new Random();
            int randomAMT = random.nextInt(1000) + 1;
            int num_vertices = 1000;

            Map<Integer, Integer> representative = new HashMap<>();
            Graph<Integer> graph = new UndirectedAdjacencyList(num_vertices);

            for (int i = 0; i < num_vertices - 1; ++i)
            {
                int randNum1 = random.nextInt(randomAMT);
                int randNum2 = random.nextInt(randomAMT);
                graph.addEdge(randNum1, randNum2);

            }

            ConnectedComponents.connected_components(graph, representative);
            assertEquals(num_vertices, representative.size());

            for (int i = 0; i < graph.numVertices(); ++i)
            {
                for (int j = i+1; j<graph.numVertices(); ++j)
                {
                    if (((UndirectedAdjacencyList) graph).hasEdge(i, j))
                    {
                        assertTrue(representative.containsKey(i));
                        assertEquals(representative.get(i), representative.get(j));

                        int currentRep = representative.get(i);
                        assertEquals(currentRep, representative.get(currentRep));
                        assertEquals(graph.numVertices(), representative.size());
                    }
                }
            }

        }
    }

    @Test
    public void test_disconnected_graph()
    {
        Graph<Integer> graph = new UndirectedAdjacencyList(5);
        graph.addEdge(0,1);
        graph.addEdge(2,3);

        Map<Integer, Integer> m = new HashMap<>();
        ConnectedComponents.connected_components(graph, m);

        assertEquals(0,m.get(0));
        assertEquals(0,m.get(1));
        assertEquals(2,m.get(2));
        assertEquals(2,m.get(3));

        assertEquals(graph.numVertices(), m.size());
        assertEquals(5, graph.numVertices());
        assertNotEquals(m.get(0), m.get(2));

        HashMap<Integer, Integer> result = new HashMap<>();
        result.put(0,0);
        result.put(1,0);
        result.put(2,2);
        result.put(3,2);
        result.put(4,4);
        assertEquals(m, result);

    }
    
}
