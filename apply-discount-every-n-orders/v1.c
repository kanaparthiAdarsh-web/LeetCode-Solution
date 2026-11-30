/*
 * AnyPush — AI explanation
 * This solution efficiently handles orders by using a direct array lookup (priceMap) for product prices, allowing O(1) price retrieval. An internal counter tracks orders to apply discounts every 'n' transactions.
 *
 * Creation time is O(P) to populate the price map for P initial products. Each bill calculation is O(M) for M items, as product price lookups are O(1). Space complexity is O(MaxProductID), which is constant given the problem's constraints (product IDs up to 200).
 *
 * This array-based approach is optimal for the small, contiguous range of product IDs, providing superior speed compared to a hash map by avoiding hashing overhead. A naive approach without the priceMap would re-search prices for each item, costing O(M*P) per bill. While fast, this fixed-size array is less flexible for sparse or very large product ID ranges; a hash map would be preferred in such scenarios.
 */

typedef struct {
    int n;
    int discount;
    int count;
    int priceMap[201];
} Cashier;

Cashier* cashierCreate(int n, int discount, int* products, int productsSize, int* prices, int pricesSize) {
    Cashier* obj = (Cashier*)calloc(1, sizeof(Cashier));
    obj->n = n;
    obj->discount = discount;
    obj->count = 0;
    
    for (int i = 0; i < productsSize; i++) {
        obj->priceMap[products[i]] = prices[i];
    }
    
    return obj;
}

double cashierGetBill(Cashier* obj, int* product, int productSize, int* amount, int amountSize) {
    obj->count++;
    long long bill = 0;
    
    for (int i = 0; i < productSize; i++) {
        bill += (long long)obj->priceMap[product[i]] * amount[i];
    }
    
    if (obj->count % obj->n == 0) {
        return bill * (100 - obj->discount) / 100.0;
    }
    
    return (double)bill;
}

void cashierFree(Cashier* obj) {
    free(obj);
}
