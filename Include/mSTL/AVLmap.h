#pragma once
#include <stdexcept>
#include "mfunction.h"
#include "pair.h"
template <typename KT, typename VT>
struct BNode
{
	BNode<KT, VT>* _par;
	BNode<KT, VT>* _left;
	BNode<KT, VT>* _right;

	size_t _height;
	VT _value;
	KT _key;

	BNode()
		:_par(nullptr), _left(nullptr), _right(nullptr), _height(1), _value(VT()), _key(KT())
	{
		;
	}

	BNode(const KT& key, const VT& value, BNode<KT, VT>* par = nullptr, BNode<KT, VT>* left = nullptr
		, BNode<KT, VT>* right = nullptr)
		:_par(par), _left(left), _right(right), _height(1), _value(value), _key(key)
	{
		;
	}
};



template <typename KT, typename VT>
class AVLmap {

public:
	// c & d

	AVLmap();

	~AVLmap();

	//getter

	BNode<KT, VT>* find(const KT& key) const;
	BNode<KT, VT>* upper_bound(const KT& key) const;
	BNode<KT, VT>* lower_bound(const KT& key) const;
	mVector<VT> Range_query(const KT& begin , const KT& end) const;
	BNode<KT, VT>* get_min(BNode<KT, VT>* root) const;
	BNode<KT, VT>* get_max(BNode<KT, VT>* root) const;
	BNode<KT, VT>* end() const;
	mVector<VT> allValues() const;
	bool isLeaf(BNode<KT, VT>* node);
	bool empty();
	size_t size();

	//insert and delete

	BNode <KT, VT>* add(const KT& key, const VT& value);
	void pop(KT& key);
	void pop(BNode<KT, VT>* node);
	void clear();


	//operator
	VT& operator[](const KT& key);



private:
	BNode <KT, VT>* dummy;

	BNode<KT, VT>* m_root;
	BNode<KT, VT>* m_end;


	size_t m_size;
	size_t get_height(BNode<KT, VT>* node);

	int get_balance(BNode<KT, VT> *node);

	BNode<KT, VT>* Right_Rotate(BNode<KT, VT>* y);

	BNode<KT, VT>* left_Rotate(BNode<KT, VT>* y);

	pair<BNode<KT, VT>*, bool > insert(BNode<KT, VT>* root, const KT& key, const VT value);

	bool remove(BNode<KT, VT>* root, const KT& key);

	void updateTree(BNode<KT, VT>* current);

	bool remove(BNode<KT, VT>* current);

	void clearRecursive(BNode<KT, VT>* node);

	BNode<KT, VT>* search(const KT& key , BNode<KT, VT>* root) const;
	void collectValues(BNode<KT, VT>* node, mVector<VT>& out) const;
};

template<typename KT, typename VT>
inline AVLmap<KT, VT>::AVLmap()
	:m_root(nullptr), m_size(0)
{
	dummy = new BNode<KT, VT>(KT(), VT());
	m_end = new BNode<KT, VT>(KT(), VT());
}

template<typename KT, typename VT>
inline AVLmap<KT, VT>::~AVLmap()
{
	this->clear();
	delete dummy;
	delete m_end;
}

template<typename KT, typename VT>
BNode<KT, VT> * AVLmap<KT, VT>::find(const KT &key) const{
	return search(key , m_root);
}

template<typename KT, typename VT>
inline bool AVLmap<KT, VT>::empty()
{
	return m_size == 0;
}

template<typename KT, typename VT>
size_t AVLmap<KT, VT>::size() {
	return m_size;
}


template<typename KT, typename VT>
inline BNode <KT, VT>* AVLmap<KT, VT>::end() const
{
	return this->m_end;
}
template<typename KT, typename VT>
inline BNode <KT, VT>* AVLmap<KT, VT>::add(const KT& key, const VT& value)
{
	pair<BNode<KT, VT>*, bool > cur(dummy , false);
	if (empty()) {
		cur = insert(dummy, key, value);
		m_root = cur.first;
	}
	else
		cur = insert(m_root, key, value);

	if (cur.second)
		m_size++;

	return cur.first;
}

template<typename KT, typename VT>
inline void AVLmap<KT, VT>::pop(KT& key)
{
	if (remove(key))
		m_size--;
}

template<typename KT, typename VT>
inline void AVLmap<KT, VT>::pop(BNode<KT, VT>* node)
{
	if (remove(node))
		m_size--;
}

template<typename KT, typename VT>
inline void AVLmap<KT, VT>::clear()
{
	clearRecursive(m_root);
	m_root = nullptr;
	m_size = 0;
	if (dummy) {
		dummy->_left = nullptr;
		dummy->_right = nullptr;
	}
}

template<typename KT, typename VT>
inline VT& AVLmap<KT, VT>::operator[](const KT& key)
{
	BNode <KT, VT>* cur = search(key, m_root);
	if (cur != m_end) {
		return cur->_value;
	}
	else {
		return add(key, VT())->_value;
	}
}
template<typename KT, typename VT>
inline BNode<KT, VT>* AVLmap<KT, VT>::search( const KT& key , BNode<KT, VT>* root) const
{
	if (root == nullptr || root == m_end)
		return this->m_end;
	BNode<KT, VT>* cur = root;

	while (cur != nullptr and cur->_key != key) {

		if (key < cur->_key)
			cur = cur->_left;
		else if (key > cur->_key)
			cur = cur->_right;

	}
	if (cur == nullptr)
		return this->m_end;
	return cur;
}

template<typename KT, typename VT>
inline BNode<KT, VT>* AVLmap<KT, VT>::upper_bound(const KT& key)const
{
	BNode<KT, VT>* cur = m_root;
	BNode<KT, VT>* last_left = nullptr;
	while (cur != nullptr and cur->_key != key) {
		if (cur->_key > key) {
			last_left = cur;
			cur = cur->_left;
		}
		else if (cur->_key < key) {
			cur = cur->_right;
		}
	}
	if (cur) {
		BNode<KT, VT>* sub_min = get_min(cur->_right);
		if (sub_min != nullptr)
			return sub_min;
		else if (last_left != nullptr)
			return last_left;
		else
			return m_end;
	}
	else if (last_left) {
		return last_left;
	}
	else {
		return m_end;
	}
}

template<typename KT, typename VT>
inline BNode<KT, VT>* AVLmap<KT, VT>::lower_bound(const KT& key)const
{
	BNode<KT, VT>* cur = m_root;
	BNode<KT, VT>* last_right = nullptr;
	while (cur != nullptr and cur->_key != key) {
		if (cur->_key > key) {

			cur = cur->_left;
		}
		else if (cur->_key < key) {
			last_right = cur;
			cur = cur->_right;
		}
	}
	if (cur) {
		BNode<KT, VT>* sub_max = get_max(cur->_right);
		if (sub_max != nullptr)
			return sub_max;
		else if (last_right != nullptr)
			return last_right;
		else
			return m_end;
	}
	else if (last_right) {
		return last_right;
	}
	else {
		return m_end;
	}
}

template<typename KT, typename VT>
mVector<VT> AVLmap<KT, VT>::Range_query(const KT &begin, const KT &end) const
{
	mVector<BNode<KT, VT> *> stc;
	mVector<VT> res;
	stc.push_back(m_root);

	while (stc.size() > 0) {
		auto top = stc.back();
		stc.pop_back();
		if ( top == nullptr)
			continue;

		if (top->_key >= begin and top->_key <= end) {
			res.push_back(top->_value);
			stc.push_back(top->_left);
			stc.push_back(top->_right);
		}
		else if ( top->_key <=begin) {
			if (top->_key == begin)
				res.push_back(top->_value);
			stc.push_back(top->_right);
		}
		else {
			if (top->_key == end)
				res.push_back(top->_value);
			stc.push_back(top->_left);
		}
	}

	return res;
}

template<typename KT, typename VT>
inline BNode<KT, VT>* AVLmap<KT, VT>::get_min(BNode<KT, VT>* root)const
{
	if (root == nullptr)
		return m_end;
	BNode<KT, VT>* cur = root;
	while (cur->_left != nullptr)
		cur = cur->_left;
	return cur;
}

template<typename KT, typename VT>
inline void AVLmap<KT, VT>::collectValues(BNode<KT, VT>* node, mVector<VT>& out) const {
	if (node == nullptr || node == m_end) return;
	collectValues(node->_left, out);
	out.push_back(node->_value);
	collectValues(node->_right, out);
}

template<typename KT, typename VT>
inline mVector<VT> AVLmap<KT, VT>::allValues() const {
	mVector<VT> out;
	collectValues(m_root, out);
	return out;
}
template<typename KT, typename VT>
inline BNode<KT, VT>* AVLmap<KT, VT>::get_max(BNode<KT, VT>* root) const
{
	if (root == nullptr)
		return m_end;
	BNode<KT, VT>* cur = root;
	while (cur->_right != nullptr)
		cur = cur->_right;
	return cur;
}
template<typename KT, typename VT>
inline bool AVLmap<KT, VT>::isLeaf(BNode<KT, VT>* node)
{
	return node == nullptr || (node->_left == nullptr && node->_right == nullptr);
}

template<typename KT, typename VT>
inline size_t AVLmap<KT, VT>::get_height(BNode<KT, VT>* node)
{
	if (node == nullptr)
		throw std::runtime_error("nullptr passed for get height");
	return node->_height;
}

template<typename KT, typename VT>
inline int AVLmap<KT, VT>::get_balance(BNode<KT, VT> *node)
{
	if (node == nullptr)
		throw std::runtime_error("nullptr passed for get balance");
	return (node->_left ? node->_left->_height : 0) - (node->_right ? node->_right->_height : 0);
}

template<typename KT, typename VT>
inline BNode<KT, VT>* AVLmap<KT, VT>::Right_Rotate(BNode<KT, VT>* y)
{
	if (y == nullptr)
		return nullptr;

	BNode<KT, VT>* x = y->_left;
	BNode<KT, VT>* z = x->_right;

	x->_right = y;
	y->_left = z;
	if (z) z->_par = y;
	x->_par = y->_par;
	y->_par = x;
	y->_height = mf::max(y->_left ? y->_left->_height : 0, y->_right ? y->_right->_height : 0) + 1;
	x->_height = mf::max(x->_left ? x->_left->_height : 0, x->_right ? x->_right->_height : 0) + 1;

	return x;
}

template<typename KT, typename VT>
inline BNode<KT, VT>* AVLmap<KT, VT>::left_Rotate(BNode<KT, VT>* y)
{
	if (y == nullptr)
		return nullptr;

	BNode<KT, VT>* x = y->_right;
	BNode<KT, VT>* z = x->_left;

	x->_left = y;
	y->_right = z;
	if (z) z->_par = y;
	x->_par = y->_par;
	y->_par = x;
	y->_height = mf::max(y->_left ? y->_left->_height : 0, y->_right ? y->_right->_height : 0) + 1;
	x->_height = mf::max(x->_left ? x->_left->_height : 0, x->_right ? x->_right->_height : 0) + 1;

	return x;
}

template<typename KT, typename VT>
inline pair<BNode<KT, VT>*, bool > AVLmap<KT, VT>::insert(BNode<KT, VT>* root, const KT& key, const VT value)
{
	BNode<KT, VT>* cur = root;
	BNode<KT, VT>* par = root;
	while (cur != nullptr and cur->_key != key) {
		par = cur;
		if (key < cur->_key)
			cur = cur->_left;
		else if (key > cur->_key)
			cur = cur->_right;
	}
	if (cur != nullptr)
		return pair(cur, false);

	auto _node = new BNode<KT, VT>(key, value);
	_node->_par = par;
	_node->_height = 1;
	if (key < par->_key) {
		par->_left = _node;
	}
	else {
		par->_right = _node;
	}

	updateTree(par);
	return pair(_node, true);
}

template<typename KT, typename VT>
inline bool AVLmap<KT, VT>::remove(BNode<KT, VT>* root, const KT& key)
{
	BNode<KT, VT>* cur = search(key , root);

	if (cur != m_end) {
		BNode<KT, VT>* par = cur->_par;
		bool right_child = false;
		if (par and par->_right == cur)
			right_child = true;

		if (cur->_left != nullptr and cur->_right != nullptr) {
			BNode<KT, VT>* swcp = get_min(cur->_right);
			cur->_key = swcp->_key;
			cur->_value = swcp->_value;
			remove(swcp);
		}
		else if (cur->_left != nullptr) {
			cur->_left->_par = cur->_par;
			if (par) {
				if (right_child) par->_right = cur->_left;
				else par->_left = cur->_left;
			}
			if (!par || par == dummy) m_root = cur->_left;
			delete cur;
		}
		else if (cur->_right != nullptr) {
			cur->_right->_par = cur->_par;
			if (par) {
				if (right_child) par->_right = cur->_right;
				else par->_left = cur->_right;
			}
			if (!par || par == dummy) m_root = cur->_right;
			delete cur;
		}
		else {
			if (par) {
				if (right_child) par->_right = nullptr;
				else par->_left = nullptr;
			}
			if (!par || par == dummy) m_root = nullptr;
			delete cur;
		}
		if (par && par != dummy)
			updateTree(par);
		else if (m_root != nullptr)
			updateTree(m_root);
		return true;
	}
	return false;
}

template<typename KT, typename VT>
inline void AVLmap<KT, VT>::updateTree(BNode<KT, VT>* par)
{
	do {
		size_t lh = par->_left ? par->_left->_height : 0;
		size_t rh = par->_right ? par->_right->_height : 0;
		par->_height = 1 + mf::max(lh, rh);
		int balance = get_balance(par);
		BNode<KT, VT>* parpar = par->_par;
		bool flag = false;
		if (parpar != nullptr && parpar->_right == par)
			flag = true;
		// balance check

		// left left
		if (balance > 1 && ( par->_left ? get_balance(par->_left) >= 0 : true)) {
			par = Right_Rotate(par);
		}
		// left right
		else if (balance > 1 && (par->_left ? get_balance(par->_left) < 0 : false)) {
			par->_left = left_Rotate(par->_left);
			par = Right_Rotate(par);
		}
		// right right
		else if (balance < -1 && (par->_right ? get_balance(par->_right) <= 0 : true)) {
			par = left_Rotate(par);
		}
		// right left
		else if (balance < -1 && (par->_right ? get_balance(par->_right) > 0 : false)) {
			par->_right = Right_Rotate(par->_right);
			par = left_Rotate(par);
		}
		if (parpar != nullptr) {
			if (flag) {
				parpar->_right = par;
			}
			else {
				parpar->_left = par;
			}
			if (parpar == dummy)
				m_root = par;
		}

		par = parpar;
	} while (par != nullptr && par != dummy);
}

template<typename KT, typename VT>
inline void AVLmap<KT, VT>::clearRecursive(BNode<KT, VT>* node)
{
	if (node == nullptr || node == dummy || node == m_end)
		return;
	clearRecursive(node->_left);
	clearRecursive(node->_right);
	delete node;
}

template<typename KT, typename VT>
inline bool AVLmap<KT, VT>::remove(BNode<KT, VT>* cur)
{
	if (cur != nullptr and cur != m_end) {
		BNode<KT, VT>* par = cur->_par;
		bool right_child = false;
		if (par and par->_right == cur)
			right_child = true;

		if (cur->_left != nullptr and cur->_right != nullptr) {
			BNode<KT, VT>* swcp = get_min(cur->_right);
			cur->_key = swcp->_key;
			cur->_value = swcp->_value;
			remove(swcp);
		}
		else if (cur->_left != nullptr) {
			cur->_left->_par = cur->_par;
			if (par) {
				if (right_child) par->_right = cur->_left;
				else par->_left = cur->_left;
			}
			if (!par || par == dummy) m_root = cur->_left;
			delete cur;
		}
		else if (cur->_right != nullptr) {
			cur->_right->_par = cur->_par;
			if (par) {
				if (right_child) par->_right = cur->_right;
				else par->_left = cur->_right;
			}
			if (!par || par == dummy) m_root = cur->_right;
			delete cur;
		}
		else {
			if (par) {
				if (right_child) par->_right = nullptr;
				else par->_left = nullptr;
			}
			if (!par || par == dummy) m_root = nullptr;
			delete cur;
		}
		if (par && par != dummy)
			updateTree(par);
		else if (m_root != nullptr)
			updateTree(m_root);
		return true;
	}
	return false;
}
