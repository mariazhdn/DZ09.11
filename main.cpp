#include <iostream>
using namespace std;

typedef unsigned int uint;

class Sorting
{
    int *_arr = nullptr;
    size_t _size = 0;

    bool is_sorted(const int *arr, size_t n) const
    {
        for (size_t i = 0; i < n - 1; i++)
        {
            if (arr[i] > arr[i + 1])
            {
                return false;
            }
        }
        return true;
    }

    void quick_sort(int left, int right, long long &iterations)
    {
        if (left >= right)
        {
            return;
        }

        int pivot = _arr[(left + right) / 2];
        int i = left;
        int j = right;

        while (i <= j)
        {
            while (_arr[i] < pivot)
            {
                i++;
            }
            while (_arr[j] > pivot)
            {
                j--;
            }
            if (i <= j)
            {
                int temp = _arr[i];
                _arr[i] = _arr[j];
                _arr[j] = temp;
                i++;
                j--;
                iterations++;
            }
        }

        if (left < j)
        {
            quick_sort(left, j, iterations);
        }
        if (i < right)
        {
            quick_sort(i, right, iterations);
        }
    }
public:
    Sorting(int *arr, size_t size)
    {
        if (size != 0 && arr != nullptr)
        {
            _size = size;
            _arr = new int[size];
            for (size_t i = 0; i < _size; ++i)
            {
                _arr[i] = arr[i];
            }
        }
    }

    int *get_arr()
    {
        return _arr;
    }

    void quick_sort_asc()
    {
        long long iterations = 0;
        if (_arr != nullptr && _size > 1)
        {
            quick_sort(0, (int)_size - 1, iterations);
        }
        cout << "Iterations: " << iterations << endl;
    }

    void gnome_sort_asc()
    {
        int count = 0;
        if (_size > 1 && _arr != nullptr)
        {
            size_t i = 0;
            while (i < _size - 1)
            {
                if (_arr[i] > _arr[i + 1])
                {
                    swap(_arr[i], _arr[i + 1]);
                    if (i == 0)
                    {
                        ++i;
                    }
                    else
                    {
                        --i;
                    }

                    count++;
                }
                else
                {
                    ++i;
                }
            }
        }
        cout << "Swap count: " << count << endl;
    }

    void stupid_sort_asc()
    {
        if (_arr == nullptr || _size <= 1)
            return;

        int temp;
        int count = 0;

        for (int i = 0; i < (int)_size - 1; i++)
        {
            if (_arr[i] > _arr[i + 1])
            {
                temp = _arr[i];
                _arr[i] = _arr[i + 1];
                _arr[i + 1] = temp;
                i = -1;

                count++;
            }
        }
        cout << "Swap count: " << count << endl;
    }

    void bubble_sort_asc()
    {
        long long iterations = 0;
        if (_arr != nullptr && _size > 0)
        {
            for (int i = 0; i < (int)_size - 1; i++)
            {
                bool swapped = false;
                for (int j = 0; j < (int)_size - 1 - i; j++)
                {
                    iterations++;
                    if (_arr[j] > _arr[j + 1])
                    {
                        swap(_arr[j], _arr[j + 1]);
                        swapped = true;
                    }
                }
                if (!swapped)
                {
                    break;
                }
            }
        }
        cout << "Iterations: " << iterations << endl;
    }

    void selection_sort_min(int &iterations)
    {
        iterations = 0;

        if (_arr != nullptr && _size > 0)
        {
            if (is_sorted(_arr, _size))
            {
                cout << "Array is already sorted!\n";
                return;
            }

            int min_index;
            for (size_t i = 0; i < _size - 1; i++)
            {
                min_index = i;
                for (size_t j = i; j < _size; j++)
                {
                    ++iterations;
                    if (_arr[j] < _arr[min_index])
                    {
                        min_index = j;
                    }
                }
                if (i != min_index)
                {
                    swap(_arr[i], _arr[min_index]);
                }
            }
        }
    }
    void selection_sort_max(int &iterations)
    {
        iterations = 0;

        if (_arr != nullptr && _size > 0)
        {
            if (is_sorted(_arr, _size))
            {
                cout << "Array is already sorted!\n";
                return;
            }

            int max_index;
            for (int i = (int)_size - 1; i > 0; i--)
            {
                max_index = i;
                for (int j = i; j >= 0; j--)
                {
                    ++iterations;
                    if (_arr[j] > _arr[max_index])
                    {
                        max_index = j;
                    }
                }
                if (i != max_index)
                {
                    swap(_arr[i], _arr[max_index]);
                }
            }
        }
    }

    void insertSort()
    {
        long long iterations = 0;

        for (int i = 1; i < _size; i++)
        {
            int insert = _arr[i];
            int j = i - 1;

            while (j >= 0 && _arr[j] > insert)
            {
                iterations++;
                _arr[j + 1] = _arr[j];
                j = j - 1;
            }

            _arr[j + 1] = insert;
        }

        cout << "Iterations: " << iterations << endl;
    }

    ~Sorting()
    {
        if (_arr != nullptr)
        {
            delete[] _arr;
        }
    }
};

void fill_array_randomly(int *arr, uint size)
{
    for (uint i = 0; i < size; i++)
    {
        arr[i] = rand() % 101;
    }
}

int main()
{
    srand(time(0));

    size_t n;
    cout << "Enter n: ";
    cin >> n;

    if (n > 0)
    {
        int *base_arr = new int[n];
        fill_array_randomly(base_arr, n);

        int *arr_gnome = new int[n];
        int *arr_stupid = new int[n];
        int *arr_bubble = new int[n];
        int *arr_select_min = new int[n];
        int *arr_select_max = new int[n];
        int *arr_insert = new int[n];
        int *arr_quick = new int[n];

        for (size_t i = 0; i < n; i++)
        {
            arr_gnome[i] = base_arr[i];
            arr_stupid[i] = base_arr[i];
            arr_bubble[i] = base_arr[i];
            arr_select_min[i] = base_arr[i];
            arr_select_max[i] = base_arr[i];
            arr_insert[i] = base_arr[i];
            arr_quick[i] = base_arr[i];
        }

        Sorting s_gnome(arr_gnome, n);
        Sorting s_stupid(arr_stupid, n);
        Sorting s_bubble(arr_bubble, n);
        Sorting s_select_min(arr_select_min, n);
        Sorting s_select_max(arr_select_max, n);
        Sorting s_insert(arr_insert, n);
        Sorting s_quick(arr_quick, n);

        cout << "\nComparing sorting algorithms for " << n << " elements:\n" << endl;

        cout << " Gnome Sort:" << endl;
        s_gnome.gnome_sort_asc();

        cout << "\n Stupid Sort:" << endl;
        s_stupid.stupid_sort_asc();

        cout << "\n Bubble Sort:" << endl;
        s_bubble.bubble_sort_asc();

        cout << "\n Selection Sort (Min):" << endl;
        int select_min_iter = 0;
        s_select_min.selection_sort_min(select_min_iter);
        cout << "Iterations: " << select_min_iter << endl;

        cout << "\n Selection Sort (Max):" << endl;
        int select_max_iter = 0;
        s_select_max.selection_sort_max(select_max_iter);
        cout << "Iterations: " << select_max_iter << endl;

        cout << "\n Insert sort:" << endl;
        s_insert.insertSort();
        
        cout << "\n Quick sort:" << endl;
        s_quick.quick_sort_asc();

        delete[] base_arr;
        delete[] arr_gnome;
        delete[] arr_stupid;
        delete[] arr_bubble;
        delete[] arr_select_min;
        delete[] arr_select_max;
        delete[] arr_insert;
        delete[] arr_quick;
    }

    return 0;
}

/*
ВИСНОВОК 
На 1000 елементів найменше ітерацій зробив Quick sort: усього 3126 у першому запуску та 3083 у другому.
Далі йдуть інші алгоритми: 
Gnome sort, Stupid sort та Insert sort показали однакові результати: 253 717 ітерацій у першому запуску і 248 571 у другому.
Bubble sort виконав 499 200 ітерацій спочатку і 497 547 наступного разу.
Selection sort (і Min, і Max) стабільно видав по 500 499 ітерацій в обох запусках.
Висновок простий: Quick sort виграє з величезним відривом і працює у десятки разів швидше за решту алгоритмів із цього списку. 
 */