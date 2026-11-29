#ifndef __OPTIMIZATION_H__ 
#define __OPTIMIZATION_H__ 

////////////////////////////////////////////////////////////////////////// 
// class COptimization 
// 
// $ 求函数一个或多个参数的最小值 
// 
// 该类默认对一个参数优化，一般只要输入优化参数数目 
// 优化目标函数就可以使用。 
////////////////////////////////////////////////////////////////////////// 
// 
// 输入函数： 
// 
// @MaxIterationStep: 最大迭代次数， 默认 1000 
// @ParameterNumbers: 优化参数数目， 默认 1 
// @InitMatrix: 初始化矩阵参数(N*N)， 默认 
// @Tolerance: 容许公差， 默认 1E-7 
// 
// 执行函数： 
// 
// @ExecutePowell: 利用powell方法进行多参数优化 
// @ExecuteBrent: 利用brent方法进行单参数优化 
// 
// 输出函数： 
// 
// @OptimizatedParameters: 优化结果数据 
// @ObjectiveFunctionValue: 目标函数在优化值处的值 
// 
// 使用示例： 
// 
// 1. 单参数 
// double objfun(double a){ 
// return (a-5.0)*a
// } 
// double value 
// COptimization opt; 
// if(opt.ExecuteBrent(objfun, -10, -1)) opt.OptimizatedParameters(&value); 
// 
// 2. 多参数 
// double objfun(double *a){ 
// double sum = 0; 
// for(int i = 0; i < DataPoints; ++i) 
// sum += SQR(Exps[i] - Theo(a)); 
// return sum;
// } 
// double value[3] 
// COptimization opt(3); 
// double ival[3] = {-1, 0, 1}; 
// if(opt.ExecutePowell(objfun, ival)) opt.OptimizatedParameters(value); 
// 
namespace
{
	static int ncom; //公用变量 
	static double *pcom_p; //公用变量 
	static double *xicom_p; //公用变量 
	static double (*nrfunc)(double*,bool &good); //公用函数指针 

	static double *pleft;//区间左边
	static double *pright;//区间右边
} 

class COptimization 
{ 
private: 
	typedef double (*Reff)(double *,bool &good); 
	typedef double (*Ptrf)(double,bool &good ); 

public: 
	COptimization(int n = 1); 
	~COptimization(){ FreeMemory(); } 

	//主要方法 
	void ParameterNumbers(int n){ FreeMemory(); num = n; AllocateMemory(); } 

	//利用powell方法对一个或多个参数优化 
	bool ExecutePowell(Reff obj, double *a = 0, double *pmx=0, double *pmn=0 ); 

	//利用brent方法对一个参数优化，需给出参数所在的区间 
	bool ExecuteBrent(Ptrf obj, double mx,double mn,double vFrom = 0, double vTo = 1); 

	void OptimizatedParameters(double *a){ for(int i=0; i<num; ++i) a[i]=coef[i];} 

	void OptimizatedParameters(double &a){ a = vmin; } 

	//void OptimizatedParameters(double *a){ 
	// if(method) for(int i=0; i<num; ++i) a[i]=coef[i]; 
	// else *a = vmin; 
	//} 

	//其它方法 
	void InitMatrix(double **m) 
	{ 
		for(int i=0; i<num; ++i) 
			for(int j = 0; j<num; ++j) 
				matx[i][j]=m[i][j]; 
		setm = true; 
	} 

	void MaxIterationStep(int s){ ITMAX = s; } 

	void Tolerance(double eps){ ftol = eps; } 

	double ObjectiveFunctionValue()const{ return fret; } 


private: 

	double brent(double ax, double bx, double cx, Ptrf f, double tol, double &xmin, int &flag, bool &good); 
	void mnbrak(double &ax, double &bx, double &cx, double &fa, double &fb, double &fc, Ptrf func, bool &good); 
	void mnbrak(double &ax, double &bx, double &cx, double &fa, double &fb, double &fc, double mx, double mn, Ptrf func, bool &good); 
	void linmin(double *p, double *xi, double &fret, Reff func, bool &good); 
	bool powell(double *p, double **xi, double ftol, int &iter, double &fret, Reff func, bool &good); 

	void shft2(double &a, double &b, const double c){ a=b; b=c; } 

	void shft3(double &a, double &b, double &c, const double d){ a=b; b=c; c=d; } 

	double SQR(double x){ return x * x; } 

	void SWAP(double &a, double &b){ double dum=a; a=b; b=dum; } 

	double SIGN(const double &a, const double &b){return b >= 0?(a>=0?a:-a):(a>=0?-a:a);} 

	double MAX(const double &a, const double &b){return b > a ? (b) : (a);} 

	static double confine(double &x,double mx,double mn){if(mx<mn){double dum;dum=mx;mx=mn;mn=dum;};if(x>mx)x=mx;if(x<mn)x=mn;return x;};
	static double confine(double &x);


	void AllocateMemory(); 

	void FreeMemory(); 

	static double f1dim(double x,bool &good) 
	{ 
		int j; 
		double *xt = new double [ncom]; 
		//Vec_Dp &pcom=*pcom_p,&xicom=*xicom_p; 
		double *pcom = pcom_p, *xicom = xicom_p; 
		for (j=0;j<ncom;j++) 
		{
			xt[j]=pcom[j]+x*xicom[j];
		}
		//delete []xt; 
		double val = nrfunc(xt,good); 
		delete []xt; 
		return val; 
	} 

	bool setm; //是否设置优化方向初始矩阵 

	int num; //优化参数 
	int ITMAX; //最大迭代数 
	int iter; //实际迭代步数 
	int method; //优化方法 0: 1-D brent, 2: M-D Powell 

	double vmin; //一维优化参数 
	double ftol; //容许差 
	double fret; //目标函数值 


	double *coef; //多维优化参数值 
	double **matx; //多维优化参数方向的初始值 

}; 

////////////////////////////////////////////////////////////////////////// 

inline COptimization::COptimization(int n ) 
{ 
	num = n; 
	ftol = 1e-7; 
	ITMAX = 1000; 
	iter = 0; 
	fret = 0.; 
	vmin = 0.; 
	method = 0; 
	setm = false; 

	AllocateMemory(); 
} 


inline void COptimization::AllocateMemory() 
{ 
	pcom_p = new double [num]; 
	xicom_p = new double [num]; 
	coef = new double [num]; 
	matx = new double *[num]; 
	for(int i = 0; i < num; ++i) 
	{ 
		coef[i] = 0.; 
		matx[i] = new double [num]; 
		for(int j = 0; j < num; ++j) 
			matx[i][j]=(i == j ? 1.0 : 0.0); 
	} 
	pleft = new double[num];
	pright = new double[num];
} 


inline void COptimization::FreeMemory() 
{ 
	for(int i = 0; i < num; ++i) 
	{
		if(matx[i]!=0)
		{
			delete []matx[i];
			matx[i]=0;
		}
	} 
	delete []matx; 
	matx=0;
	delete []pcom_p;
	pcom_p=0;
	delete []xicom_p;
	xicom_p=0;
	delete []coef;
	coef=0;

	delete []pleft;
	pleft=0;
	delete []pright;
	pright=0;
} 
/*
double COptimization::confine(double x)
{
	double *pcom = pcom_p, *xicom = xicom_p; 
	double dum;
	for(int i=0;i<ncom;i++)
	{
		if(pright[i]<pleft[i])
		{
			dum=pright[i];
			pright[i]=pleft[i];
			pleft[i]=dum;
		}
		if(pcom[i]+x*xicom[i]>pright[i])xicom[i]=(pright[i]-pcom[i])/x;
		if(pcom[i]+x*xicom[i]<pleft[i])xicom[i]=(pleft[i]-pcom[i])/x;
	}
	return 0;
}
*/
double COptimization::confine(double &x)
{
	double *pcom = pcom_p, *xicom = xicom_p; 
	double dum;
	for(int i=0;i<ncom;i++)
	{
		if(pright[i]<pleft[i])
		{
			dum=pright[i];
			pright[i]=pleft[i];
			pleft[i]=dum;
		}
		if(pcom[i]+x*xicom[i]>pright[i])x=(pright[i]-pcom[i])/xicom[i];
		if(pcom[i]+x*xicom[i]<pleft[i])x=(pleft[i]-pcom[i])/xicom[i];
	}
	return 0;
}

inline bool COptimization::ExecutePowell(Reff obj, double *a,double *pmx,double *pmn) 
{ 
	method = 1; 
	if(a && pmx && pmn )
	{
		for(int i = 0; i < num; ++i)
		{
			coef[i] = a[i];
			pleft[i]=pmn[i];
			pright[i]=pmx[i];
		}
	}
	else
		return false;
	bool good=true;
	return powell(coef, matx, ftol, iter, fret, obj,good); 
} 


inline bool COptimization::ExecuteBrent(Ptrf obj, double mx,double mn, double vFrom, double vTo) 
{ 
	method = 0; 
	int flag; 
	double cx, fa, fb, fc; 
	bool good=true;
	mnbrak(vFrom,vTo,cx,fa,fb,fc,mx,mn,obj,good); 
	fret = brent(vFrom,vTo,cx,obj, ftol,vmin, flag,good); 
	return flag ? true : false; 
} 

inline void COptimization::mnbrak(double &ax, double &bx, double &cx, double &fa, 
								  double &fb, double &fc, Ptrf func,bool &good) 
{ 
	const double GOLD=1.618034,GLIMIT=100.0,TINY=1.0e-20; 
	double ulim,u,r,q,fu; 
	double val;

	confine(ax);
	confine(bx);

	fa=func(ax,good); 
	if(!good)return;
	fb=func(bx,good); 
	if(!good)return;
	if (fb > fa)
	{ 
		SWAP(ax,bx); 
		SWAP(fb,fa); 
	} 
	cx=bx+GOLD*(bx-ax); 
	confine(cx);
	fc=func(cx,good); 
	if(!good)return;
	while (fb > fc)
	{ 
		r=(bx-ax)*(fb-fc); 
		q=(bx-cx)*(fb-fa); 
		u=bx-((bx-cx)*q-(bx-ax)*r)/(2.0*SIGN(MAX(fabs(q-r),TINY),q-r)); 
		confine(u);
		ulim=bx+GLIMIT*(cx-bx); 
		confine(ulim);
		if ((bx-u)*(u-cx) > 0.0)
		{ 
			fu=func(u,good); 
			if(!good)return;
			if (fu < fc)
			{ 
				ax=bx; 
				bx=u; 
				fa=fb; 
				fb=fu; 
				return; 
			}
			else if (fu > fb)
			{ 
				cx=u; 
				fc=fu; 
				return; 
			} 
			u=cx+GOLD*(cx-bx); 
			confine(u);
			fu=func(u,good); 
			if(!good)return;
		}
		else if ((cx-u)*(u-ulim) > 0.0)
		{ 
			fu=func(u,good); 
			if(!good)return;
			if (fu < fc)
			{ 
				//shft3(bx,cx,u,cx+GOLD*(cx-bx)); 
				val=cx+GOLD*(cx-bx);
				confine(val);
				shft3(bx,cx,u,val); 
				shft3(fb,fc,fu,func(u,good)); 
				if(!good)return;
			} 
		}
		else if ((u-ulim)*(ulim-cx) >= 0.0)
		{ 
			u=ulim; 
			fu=func(u,good); 
			if(!good)return;
		}
		else
		{ 
			u=cx+GOLD*(cx-bx); 
			confine(u);
			fu=func(u,good); 
			if(!good)return;
		} 
		shft3(ax,bx,cx,u); 
		shft3(fa,fb,fc,fu); 
	} 
} 

inline void COptimization::mnbrak(double &ax, double &bx, double &cx, double &fa, 
								  double &fb, double &fc, double mx, double mn, Ptrf func,bool &good) 
{ 
	const double GOLD=1.618034,GLIMIT=100.0,TINY=1.0e-20; 
	double ulim,u,r,q,fu; 
	double val;

	if(mx<mn)SWAP(mx,mn);
	if(fabs(mx-mn)<=1.0e-9)
	{
		ax=bx=cx=(mx+mn)/2;
		fa=fb=fc=func(ax,good);
		return;
	}

	confine(ax,mx,mn);
	confine(bx,mx,mn);

	fa=func(ax,good); 
	if(!good)return;
	fb=func(bx,good); 
	if(!good)return;
	if (fb > fa)
	{ 
		SWAP(ax,bx); 
		SWAP(fb,fa); 
	} 
	cx=bx+GOLD*(bx-ax); 
	confine(cx,mx,mn);
	fc=func(cx,good); 
	if(!good)return;
	while (fb > fc)
	{ 
		r=(bx-ax)*(fb-fc); 
		q=(bx-cx)*(fb-fa); 
		u=bx-((bx-cx)*q-(bx-ax)*r)/(2.0*SIGN(MAX(fabs(q-r),TINY),q-r)); 
		confine(u,mx,mn);
		ulim=bx+GLIMIT*(cx-bx); 
		confine(ulim,mx,mn);
		if ((bx-u)*(u-cx) > 0.0)
		{ 
			fu=func(u,good); 
			if(!good)return;
			if (fu < fc)
			{ 
				ax=bx; 
				bx=u; 
				fa=fb; 
				fb=fu; 
				return; 
			}
			else if (fu > fb)
			{ 
				cx=u; 
				fc=fu; 
				return; 
			} 
			u=cx+GOLD*(cx-bx); 
			confine(u,mx,mn);
			fu=func(u,good); 
			if(!good)return;
		}
		else if ((cx-u)*(u-ulim) > 0.0)
		{ 
			fu=func(u,good); 
			if(!good)return;
			if (fu < fc)
			{ 
				//shft3(bx,cx,u,cx+GOLD*(cx-bx)); 
				val=cx+GOLD*(cx-bx);
				confine(val,mx,mn);
				shft3(bx,cx,u,val); 
				shft3(fb,fc,fu,func(u,good)); 
				if(!good)return;
			} 
		}
		else if ((u-ulim)*(ulim-cx) >= 0.0)
		{ 
			u=ulim; 
			fu=func(u,good); 
			if(!good)return;
		}
		else
		{ 
			u=cx+GOLD*(cx-bx); 
			confine(u,mx,mn);
			fu=func(u,good); 
			if(!good)return;
		} 
		shft3(ax,bx,cx,u); 
		shft3(fa,fb,fc,fu); 
	} 
} 


inline double COptimization::brent(double ax, double bx, double cx,
								   Ptrf f, double tol, double &xmin, int &flag, bool &good) 
{ 
	flag = 1; 
	const double CGOLD=0.3819660; 
	const double ZEPS=1.0e-20; 
	int iter; 
	double a,b,d=0.0,etemp,fu,fv,fw,fx; 
	double p,q,r,tol1,tol2,u,v,w,x,xm; 
	double e=0.0; 


	a=(ax < cx ? ax : cx); 
	b=(ax > cx ? ax : cx); 
	x=w=v=bx; 
	fw=fv=fx=f(x,good); 
	if(!good)
	{
		flag=0;
		return 0.0;
	}
	for (iter=0;iter<ITMAX;iter++)
	{ 
		xm=0.5*(a+b); 
		tol2=2.0*(tol1=tol*fabs(x)+ZEPS); 
		if (fabs(x-xm) <= (tol2-0.5*(b-a)))
		{ 
			xmin=x; 
			return fx; 
		} 
		if (fabs(e) > tol1)
		{ 
			r=(x-w)*(fx-fv); 
			q=(x-v)*(fx-fw); 
			p=(x-v)*q-(x-w)*r; 
			q=2.0*(q-r); 
			if (q > 0.0) p = -p; 
				q=fabs(q); 
			etemp=e; 
			e=d; 
			if (fabs(p) >= fabs(0.5*q*etemp) || p <= q*(a-x) || p >= q*(b-x)) 
				d=CGOLD*(e=(x >= xm ? a-x : b-x)); 
			else
			{ 
				d=p/q; 
				u=x+d; 
				if (u-a < tol2 || b-u < tol2) 
				d=SIGN(tol1,xm-x); 
			} 
		}
		else
		{ 
			d=CGOLD*(e=(x >= xm ? a-x : b-x)); 
		} 
		u=(fabs(d) >= tol1 ? x+d : x+SIGN(tol1,d)); 
		fu=f(u,good); 
		if(!good)
		{
			flag=0;
			return 0.0;
		}
		if (fu <= fx)
		{ 
			if (u >= x) a=x; else b=x; 
			shft3(v,w,x,u); 
			shft3(fv,fw,fx,fu); 
		}
		else
		{ 
			if (u < x) a=u; else b=u; 
			if (fu <= fw || w == x)
			{ 
				v=w; 
				w=u; 
				fv=fw; 
				fw=fu; 
			}
			else if (fu <= fv || v == x || v == w)
			{ 
				v=u; 
				fv=fu; 
			} 
		} 
	} 
	flag = 0; 
	xmin=x; 
	return fx; 
} 


inline void COptimization::linmin(double *p, double *xi, double &fret, Reff func, bool &good) 
{ 
	int j, flag; 
	const double TOL=1.0e-8; 
	double xx,xmin,fx,fb,fa,bx,ax; 

	int n=num; 
	ncom=n; 

	nrfunc=func; 

	double *pcom = pcom_p, *xicom = xicom_p; 
	for (j=0;j<n;j++)
	{ 
		pcom[j]=p[j]; 
		xicom[j]=xi[j]; 
	} 
	ax=0.0; 
	xx=1.0; 
	confine(ax);
	confine(xx);
	mnbrak(ax,xx,bx,fa,fx,fb,f1dim,good); 
	if(!good)return;
	fret=brent(ax,xx,bx,f1dim,TOL,xmin, flag, good); 
	if(!good)return;
	for (j=0;j<n;j++)
	{ 
		xi[j] = xicom[j];//add
		xi[j] *= xmin; 
		p[j] += xi[j]; 
	} 
} 


inline bool COptimization::powell(double *p, double **xi, double ftol, int &iter,
								  double &fret, Reff func, bool &good) 
{
	const int ITMAX=500; 
	const double TINY=1.0e-20; 
	int i,j,ibig; 
	double del,fp,fptt,t; 

	int n=num; 

	double *pt, *ptt, *xit; 

	pt = new double [n]; 
	ptt = new double [n]; 
	xit = new double [n]; 

	for(i=0;i<n;i++)
	{
		confine(p[i],pright[i],pleft[i]);
	}
	fret=func(p,good); 
	if(!good)return false;
	for (j=0;j<n;j++) pt[j]=p[j]; 
	for (iter=0;true;++iter)
	{ 
		fp=fret; 
		ibig=0; 
		del=0.0; 
		for (i=0;i<n;i++)
		{ 
			for (j=0;j<n;j++) xit[j]=xi[j][i]; 
			fptt=fret; 
			linmin(p,xit,fret,func,good); 
			if(!good)return false;
			if (fptt-fret > del)
			{ 
				del=fptt-fret; 
				ibig=i+1; 
			} 
		} 
		if (2.0*(fp-fret) <= ftol*(fabs(fp)+fabs(fret))+TINY)
		{ 
			delete []pt; 
			delete []ptt; 
			delete []xit; 
			return true; 
		} 
		if (iter == ITMAX) 
		{ 
			delete []pt; 
			delete []ptt; 
			delete []xit; 
			return false; 
			//cerr<<"powell exceeding maximum iterations."; 
		} 
		for (j=0;j<n;j++)
		{ 
			ptt[j]=2.0*p[j]-pt[j]; 
			xit[j]=p[j]-pt[j]; 
			pt[j]=p[j]; 
		} 
		fptt=func(ptt,good); 
		if(!good)return false;
		if (fptt < fp)
		{ 
			t=2.0*(fp-2.0*fret+fptt)*SQR(fp-fret-del)-del*SQR(fp-fptt); 
			if (t < 0.0)
			{ 
				linmin(p,xit,fret,func,good);
				if(!good)return false;
				for (j=0;j<n;j++)
				{ 
					xi[j][ibig-1]=xi[j][n-1]; 
					xi[j][n-1]=xit[j]; 
				} 
			} 
		} 
	} 
} 

#endif 